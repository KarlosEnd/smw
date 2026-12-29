#pragma once

#include <functional>
#include <string>
#include <vector>
#include "types.h"

// Native Layer 3 (VRAM 0x5000) menu engine for SMW File Select.
// Renders directly into SMW's own BG3 tilemap so font, outline, palettes,
// cursor (0x3D2E), title logo, border frame, and music stay 100% original.
class MenuEngine {
public:
    struct ExtraOption {
        std::string id;
        std::string label;
        std::function<void()> on_select;
    };

    struct SubmenuItem {
        std::string id;
        std::string label;
        bool is_toggle = true;
        bool value = false;
    };

    using SaveCallback = std::function<void(const std::vector<SubmenuItem>& items)>;
    using CancelCallback = std::function<void()>;

    static MenuEngine& Instance();

    void Reset();

    // Extra options appended to the main File Select menu (below ERASE DATA).
    void ClearExtraOptions();
    void RegisterOption(const std::string& id, const std::string& label,
                        std::function<void()> on_select);
    size_t ExtraOptionCount() const { return extra_options_.size(); }
    bool TriggerExtraOption(size_t index);

    // Draws extra option labels directly into File Select Layer 3 VRAM.
    void DrawExtraOptionsToVram();

    // Native scrollable submenu rendered in the exact same BG3 region (rows 15..23).
    void OpenSubmenu(std::vector<SubmenuItem> items,
                     SaveCallback on_save,
                     CancelCallback on_cancel = nullptr);
    void CloseSubmenu();
    bool IsSubmenuOpen() const { return submenu_open_; }

    // Called each frame from GameMode08_FileSelect when IsSubmenuOpen() is true.
    void UpdateSubmenu();

private:
    MenuEngine() = default;

    void SnapshotVramArea();
    void RestoreVramArea();
    void ClearMenuArea();
    void WriteTile(int row, int col, uint16 word);
    void WriteText(int row, int col, const std::string& text, uint16 attr, int max_len = 0);
    void EnsureScrollVisible();
    void RenderSubmenuToVram();

    std::vector<ExtraOption> extra_options_;

    bool submenu_open_ = false;
    bool vram_backed_up_ = false;
    std::vector<SubmenuItem> items_;
    SaveCallback on_save_;
    CancelCallback on_cancel_;
    int selected_ = 0;     // 0..n-1 = item, n = SAVE, n+1 = CANCEL
    int scroll_top_ = 0;
    uint8 cursor_frame_ = 0;

    // Backup of rows 14..24 (11 rows) x cols 5..26 (22 cols) = 242 words.
    static constexpr int kAreaRowStart = 14;
    static constexpr int kAreaRowCount = 11;
    static constexpr int kAreaColStart = 5;
    static constexpr int kAreaColCount = 22;
    uint16 vram_backup_[kAreaRowCount * kAreaColCount]{};
};
