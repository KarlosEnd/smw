#include "menu_engine.h"
#include "audio_manager.h"
#include "common_rtl.h"
#include "io.h"
#include "lua_constants.h"
#include "snes/ppu.h"
#include <algorithm>
#include <cctype>

namespace {
constexpr uint16 kBg3TilemapBase = 0x5000;
constexpr uint16 kTileSpace      = 0x38FC; // Native blank Layer 3 tile (pal 6, prio 1)
constexpr uint16 kTileCursor     = 0x3D2E; // Native blinking yellow arrow cursor
constexpr uint16 kAttrWhite      = 0x3800; // Palette 6 (white text, prio 1)
constexpr uint16 kAttrYellow     = 0x3C00; // Palette 7 (yellow highlight, prio 1)

constexpr int kFileSelectBaseRow = 15; // Row where MARIO A starts (0x51E8)
constexpr int kFileSelectCursorCol = 8;
constexpr int kFileSelectTextCol = 10;
constexpr int kVisibleRows = 4;        // Rows 15, 17, 19, 21 (fits cleanly under logo)
constexpr int kActionsRow = 23;        // Row for SAVE / CANCEL
constexpr int kCursorCol = 6;
constexpr int kLabelCol = 8;
constexpr int kStatusCol = 23;
constexpr int kMaxLabelLen = 14;
} // namespace

MenuEngine& MenuEngine::Instance() {
    static MenuEngine instance;
    return instance;
}

void MenuEngine::Reset() {
    if (submenu_open_) {
        CloseSubmenu();
    }
    extra_options_.clear();
}

void MenuEngine::ClearExtraOptions() {
    extra_options_.clear();
}

void MenuEngine::RegisterOption(const std::string& id, const std::string& label,
                                std::function<void()> on_select) {
    for (auto& opt : extra_options_) {
        if (opt.id == id) {
            opt.label = label;
            opt.on_select = std::move(on_select);
            return;
        }
    }
    extra_options_.push_back(ExtraOption{id, label, std::move(on_select)});
}

bool MenuEngine::TriggerExtraOption(size_t index) {
    if (index >= extra_options_.size())
        return false;
    if (extra_options_[index].on_select) {
        extra_options_[index].on_select();
    }
    return true;
}

void MenuEngine::WriteTile(int row, int col, uint16 word) {
    if (!g_ppu || row < 0 || row >= 32 || col < 0 || col >= 32)
        return;
    g_ppu->vram[kBg3TilemapBase + row * 32 + col] = word;
}

void MenuEngine::WriteText(int row, int col, const std::string& text, uint16 attr, int max_len) {
    int count = static_cast<int>(text.size());
    if (max_len > 0 && count > max_len)
        count = max_len;
    for (int i = 0; i < count; ++i) {
        char c = text[i];
        int tile = LuaConstants::AsciiToSmwTile(c);
        if (tile < 0) {
            WriteTile(row, col + i, kTileSpace);
        } else {
            WriteTile(row, col + i, static_cast<uint16>(attr | (tile & 0xFF)));
        }
    }
}

void MenuEngine::DrawExtraOptionsToVram() {
    if (!g_ppu || submenu_open_)
        return;
    // Draw registered extra options right below ERASE DATA (row 23, col 10, stride 2).
    for (size_t i = 0; i < extra_options_.size(); ++i) {
        int row = kFileSelectBaseRow + static_cast<int>(4 + i) * 2;
        if (row >= 27)
            break;
        std::string label = extra_options_[i].label;
        for (char& ch : label)
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        WriteText(row, kFileSelectTextCol, label, kAttrWhite, 16);
    }
}

void MenuEngine::SnapshotVramArea() {
    if (!g_ppu)
        return;
    for (int r = 0; r < kAreaRowCount; ++r) {
        for (int c = 0; c < kAreaColCount; ++c) {
            vram_backup_[r * kAreaColCount + c] =
                g_ppu->vram[kBg3TilemapBase + (kAreaRowStart + r) * 32 + (kAreaColStart + c)];
        }
    }
    vram_backed_up_ = true;
}

void MenuEngine::RestoreVramArea() {
    if (!g_ppu || !vram_backed_up_)
        return;
    for (int r = 0; r < kAreaRowCount; ++r) {
        for (int c = 0; c < kAreaColCount; ++c) {
            g_ppu->vram[kBg3TilemapBase + (kAreaRowStart + r) * 32 + (kAreaColStart + c)] =
                vram_backup_[r * kAreaColCount + c];
        }
    }
    vram_backed_up_ = false;
}

void MenuEngine::ClearMenuArea() {
    if (!g_ppu)
        return;
    for (int r = 0; r < kAreaRowCount; ++r) {
        for (int c = 0; c < kAreaColCount; ++c) {
            WriteTile(kAreaRowStart + r, kAreaColStart + c, kTileSpace);
        }
    }
}

void MenuEngine::EnsureScrollVisible() {
    int n = static_cast<int>(items_.size());
    if (n <= kVisibleRows) {
        scroll_top_ = 0;
        return;
    }
    if (selected_ < n) {
        if (selected_ < scroll_top_)
            scroll_top_ = selected_;
        else if (selected_ >= scroll_top_ + kVisibleRows)
            scroll_top_ = selected_ - kVisibleRows + 1;
    }
}

void MenuEngine::OpenSubmenu(std::vector<SubmenuItem> items,
                             SaveCallback on_save,
                             CancelCallback on_cancel) {
    if (!submenu_open_) {
        SnapshotVramArea();
    }
    items_ = std::move(items);
    on_save_ = std::move(on_save);
    on_cancel_ = std::move(on_cancel);
    selected_ = 0;
    scroll_top_ = 0;
    cursor_frame_ = 0;
    submenu_open_ = true;
    RenderSubmenuToVram();
}

void MenuEngine::CloseSubmenu() {
    if (!submenu_open_)
        return;
    submenu_open_ = false;
    items_.clear();
    on_save_ = nullptr;
    on_cancel_ = nullptr;
    RestoreVramArea();
}

void MenuEngine::RenderSubmenuToVram() {
    if (!g_ppu || !submenu_open_)
        return;

    ClearMenuArea();

    const int n = static_cast<int>(items_.size());
    const bool blink_on = (((cursor_frame_ ^ 0x1F) & 0x18) != 0);
    const int last_visible = std::min(n, scroll_top_ + kVisibleRows);

    // Optional native scroll indicator hints when list exceeds visible rows.
    if (scroll_top_ > 0) {
        WriteText(14, 15, "-", kAttrYellow, 1);
    }
    if (last_visible < n) {
        WriteText(22, 15, "-", kAttrYellow, 1);
    }

    for (int i = scroll_top_; i < last_visible; ++i) {
        const auto& item = items_[i];
        int row = kFileSelectBaseRow + (i - scroll_top_) * 2;

        if (i == selected_ && blink_on) {
            WriteTile(row, kCursorCol, kTileCursor);
        }

        std::string label = item.label;
        for (char& ch : label) {
            if (ch == '_') ch = ' ';
            else ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        WriteText(row, kLabelCol, label, kAttrWhite, kMaxLabelLen);

        if (item.is_toggle) {
            if (item.value) {
                WriteText(row, kStatusCol, "ON", kAttrYellow, 3);
            } else {
                WriteText(row, kStatusCol, "OFF", kAttrWhite, 3);
            }
        }
    }

    if (n == 0) {
        WriteText(kFileSelectBaseRow + 2, 12, "NO MODS", kAttrWhite, 8);
    }

    // Fixed SAVE / CANCEL row at the bottom (row 23).
    if (selected_ == n && blink_on) {
        WriteTile(kActionsRow, 7, kTileCursor);
    }
    WriteText(kActionsRow, 9, "SAVE", kAttrWhite, 4);

    if (selected_ == n + 1 && blink_on) {
        WriteTile(kActionsRow, 16, kTileCursor);
    }
    WriteText(kActionsRow, 18, "CANCEL", kAttrWhite, 6);
}

void MenuEngine::UpdateSubmenu() {
    if (!submenu_open_)
        return;

    ++cursor_frame_;

    uint8 p1 = io.controller_press1();
    uint8 p2 = io.controller_press2();

    // Exact same control mapping as HandleMenuCursor_Main_ReturnsTwice in smw_00.cpp.
    bool confirm = ((p1 & 0x90) != 0) || ((p2 & 0x80) != 0); // A / B / START
    bool back    = ((p1 & 0x40) != 0) || ((p2 & 0x40) != 0); // X / Y
    bool up      = (p1 & 0x08) != 0;
    bool down    = (p1 & 0x04) != 0;
    bool left    = (p1 & 0x02) != 0;
    bool right   = (p1 & 0x01) != 0;
    bool sel     = (p1 & 0x20) != 0;

    int n = static_cast<int>(items_.size());
    int count = n + 2; // items + SAVE + CANCEL

    if (confirm) {
        if (selected_ < n) {
            if (items_[selected_].is_toggle) {
                items_[selected_].value = !items_[selected_].value;
            }
            cursor_frame_ = 0;
            AudioManager::PlaySfx3(1);
        } else if (selected_ == n) {
            // SAVE
            auto cb = on_save_;
            auto saved_items = items_;
            AudioManager::PlaySfx3(1);
            CloseSubmenu();
            if (cb) cb(saved_items);
            return;
        } else {
            // CANCEL
            auto cb = on_cancel_;
            AudioManager::PlaySfx3(1);
            CloseSubmenu();
            if (cb) cb();
            return;
        }
    } else if (back) {
        auto cb = on_cancel_;
        AudioManager::PlaySfx3(1);
        CloseSubmenu();
        if (cb) cb();
        return;
    } else if (up) {
        selected_ = (selected_ - 1 + count) % count;
        EnsureScrollVisible();
        cursor_frame_ = 0;
        AudioManager::PlaySfx3(6);
    } else if (down || sel) {
        selected_ = (selected_ + 1) % count;
        EnsureScrollVisible();
        cursor_frame_ = 0;
        AudioManager::PlaySfx3(6);
    } else if ((left || right) && selected_ >= n) {
        selected_ = (selected_ == n) ? (n + 1) : n;
        cursor_frame_ = 0;
        AudioManager::PlaySfx3(6);
    }

    RenderSubmenuToVram();
}
