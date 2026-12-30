#pragma once

#include "entity.h"
#include "common_rtl.h"
#include "snes/ppu.h"
#include "types.h"
#include <algorithm>
#include <cctype>
#include <cstring>
#include <string>

namespace LuaConstants {

struct SfxDef {
    const char* name;
    uint8 ch;
    uint8 id;
};

struct NamedU8 {
    const char* name;
    uint8 id;
};

struct NamedU16 {
    const char* name;
    uint16 id;
};

struct NamedU32 {
    const char* name;
    uint32 mask;
};

inline std::string ToLower(const char* s) {
    std::string out;
    if (!s) return out;
    while (*s) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(*s))));
        ++s;
    }
    return out;
}

// Common SMW sound effects (channel 1 = 0x1DF9, channel 2 = 0x1DFA, channel 3 = 0x1DFC)
static const SfxDef kSfxList[] = {
    // Channel 1 (0x1DF9)
    { "hit_head",         1, 0x01 },
    { "item_contact",     1, 0x02 },
    { "kick",             1, 0x03 },
    { "pipe",             1, 0x04 },
    { "midway",           1, 0x05 },
    { "fireball",         1, 0x06 },
    { "cape_spin",        1, 0x07 },
    { "swim",             1, 0x08 },
    { "hurt_stomp",       1, 0x09 },
    { "scoop",            1, 0x0A },
    { "pause",            1, 0x11 },
    { "stomp",            1, 0x13 },
    { "enemy_stomp",      1, 0x13 },
    { "jump",             1, 0x2B },
    { "coin",             1, 0x01 },
    { "correct",          1, 0x29 },
    { "wrong",            1, 0x2A },
    // Channel 2 (0x1DFA)
    { "spin_jump",        2, 0x04 },
    // Channel 3 (0x1DFC)
    { "coin_alt",         3, 0x01 },
    { "item_sprout",      3, 0x02 },
    { "vine",             3, 0x03 },
    { "spin_kill",        3, 0x04 },
    { "one_up",           3, 0x05 },
    { "fireball_3",       3, 0x06 },
    { "break_block",      3, 0x07 },
    { "spring",           3, 0x08 },
    { "bullet",           3, 0x09 },
    { "egg_hatch",        3, 0x0A },
    { "item_reserve",     3, 0x0B },
    { "item_drop",        3, 0x0C },
    { "powerup",          3, 0x0D },
    { "powerdown",        3, 0x0E },
    { "save_prompt",      3, 0x0F },
    { "magikoopa",        3, 0x10 },
    { "goal_fanfare",     3, 0x11 },
    { "goal_end",         3, 0x12 },
    { "stomp_1",          3, 0x13 },
    { "stomp_2",          3, 0x14 },
    { "stomp_3",          3, 0x15 },
    { "stomp_4",          3, 0x16 },
    { "stomp_5",          3, 0x17 },
    { "stomp_6",          3, 0x18 },
    { "stomp_7",          3, 0x19 },
    { "stomp_8",          3, 0x1A },
    { "switch_block",     3, 0x1B },
    { "yoshi_mount",      3, 0x1F },
    { "yoshi_tongue",     3, 0x21 },
    { "eat",              3, 0x21 },
    { "message",          3, 0x22 },
    { "cape_fly",         3, 0x23 },
    { "pswitch_warning",  3, 0x24 },
    { "dry_bones",        3, 0x25 },
    { "boss_hit",         3, 0x28 },
    { "menu_move",        3, 0x01 },
    { "menu_confirm",     3, 0x29 },
    { "menu_back",        3, 0x2A },
};

static const NamedU8 kMusicList[] = {
    { "overworld",       0x01 },
    { "athletic",        0x02 },
    { "underground",     0x03 },
    { "water",           0x04 },
    { "underwater",      0x04 },
    { "castle",          0x05 },
    { "ghost_house",     0x06 },
    { "bonus",           0x07 },
    { "sub_castle",      0x08 },
    { "boss",            0x09 },
    { "starman",         0x0A },
    { "switch_palace",   0x0B },
    { "p_switch",        0x0E },
    { "course_clear",    0x0D },
    { "keyhole",         0x0C },
    { "bowser_intro",    0x0F },
    { "bowser",          0x10 },
    { "bowser_phase2",   0x11 },
    { "bowser_defeated", 0x12 },
    { "title",           0x14 },
    { "yoshi_island",    0x15 },
    { "donut_plains",    0x16 },
    { "vanilla_dome",    0x17 },
    { "star_world",      0x18 },
    { "forest_illusion", 0x19 },
    { "valley_bowser",   0x1A },
    { "special_world",   0x1B },
    { "credits",         0x1C },
    { "stop",            0x80 },
};

static const NamedU8 kSpriteList[] = {
    { "green_koopa_no_shell", 0x00 },
    { "red_koopa_no_shell",   0x01 },
    { "blue_koopa_no_shell",  0x02 },
    { "yellow_koopa_no_shell",0x03 },
    { "green_koopa",          0x04 },
    { "red_koopa",            0x05 },
    { "blue_koopa",           0x06 },
    { "yellow_koopa",         0x07 },
    { "green_koopa_para",     0x08 },
    { "green_parakoopa",      0x09 },
    { "red_parakoopa",        0x0A },
    { "red_parakoopa_vert",   0x0B },
    { "green_parakoopa_bounce",0x0C },
    { "bob_omb",              0x0D },
    { "keyhole",              0x0E },
    { "goomba",               0x0F },
    { "goomba_bounce",        0x10 },
    { "buzzy_beetle",         0x11 },
    { "spiny",                0x13 },
    { "spiny_egg",            0x14 },
    { "cheep_cheep",          0x15 },
    { "piranha_plant",        0x1A },
    { "bullet_bill",          0x1C },
    { "hop_flame",            0x1D },
    { "lakitu",               0x1E },
    { "magikoopa",            0x20 },
    { "moving_coin",          0x21 },
    { "thwomp",               0x26 },
    { "thwimp",               0x27 },
    { "big_boo",              0x28 },
    { "dry_bones",            0x30 },
    { "boo",                  0x37 },
    { "yoshi_egg",            0x2C },
    { "yoshi",                0x35 },
    { "springboard",          0x2F },
    { "p_switch",             0x3E },
    { "mushroom",             0x74 },
    { "fire_flower",          0x75 },
    { "star",                 0x76 },
    { "feather",              0x77 },
    { "one_up",               0x78 },
    { "growing_vine",         0x79 },
    { "firework",             0x7A },
    { "goal_tape",            0x7B },
    { "key",                  0x80 },
    { "monty_mole",           0x4D },
    { "wiggler",              0x86 },
    { "rex",                  0xAB },
    { "chargin_chuck",        0x91 },
    { "shell_green",          0x04 },
    { "shell_red",            0x05 },
    { "throw_block",          0x53 },
    { "baby_yoshi",           0x2D },
    { "yoshi_wings",          0x36 },
};

static const NamedU32 kBehaviorList[] = {
    { "none",              kBehavior_None },
    { "gravity",           kBehavior_Gravity },
    { "solid_terrain",     kBehavior_SolidTerrain },
    { "walk_patrol",       kBehavior_WalkPatrol },
    { "turn_on_wall",      kBehavior_TurnOnWall },
    { "turn_on_ledge",     kBehavior_TurnOnLedge },
    { "stompable",         kBehavior_Stompable },
    { "hurts_player",      kBehavior_HurtsPlayer },
    { "star_killable",     kBehavior_StarKillable },
    { "fireball_killable", kBehavior_FireballKillable },
    { "shell_killable",    kBehavior_ShellKillable },
    { "carryable",         kBehavior_Carryable },
    // Convenient presets
    { "enemy_ground",      kBehavior_Gravity | kBehavior_SolidTerrain | kBehavior_WalkPatrol |
                           kBehavior_TurnOnWall | kBehavior_Stompable | kBehavior_HurtsPlayer |
                           kBehavior_StarKillable | kBehavior_FireballKillable | kBehavior_ShellKillable },
    { "enemy_ledge",       kBehavior_Gravity | kBehavior_SolidTerrain | kBehavior_WalkPatrol |
                           kBehavior_TurnOnWall | kBehavior_TurnOnLedge | kBehavior_Stompable |
                           kBehavior_HurtsPlayer | kBehavior_StarKillable | kBehavior_FireballKillable |
                           kBehavior_ShellKillable },
    { "enemy_flying",      kBehavior_WalkPatrol | kBehavior_Stompable | kBehavior_HurtsPlayer |
                           kBehavior_StarKillable | kBehavior_FireballKillable | kBehavior_ShellKillable },
    { "shell_vanilla",     kBehavior_Gravity | kBehavior_SolidTerrain | kBehavior_WalkPatrol |
                           kBehavior_TurnOnWall | kBehavior_TurnOnLedge | kBehavior_Stompable |
                           kBehavior_HurtsPlayer | kBehavior_ShellKillable | kBehavior_Carryable },
    { "all",               0xFFFFFFFFu },
};

static const NamedU8 kPowerupList[] = {
    { "small", 0 },
    { "big",   1 },
    { "super", 1 },
    { "cape",  2 },
    { "fire",  3 },
};

static const NamedU8 kGameModeList[] = {
    { "nintendo_presents", 0x01 },
    { "title_screen",      0x05 },
    { "title_demo",        0x07 },
    { "file_select",       0x08 },
    { "player_select",     0x0A },
    { "overworld",         0x0E },
    { "load_level",        0x11 },
    { "level",             0x14 },
    { "in_level",          0x14 },
    { "cutscene",          0x19 },
    { "ending",            0x1B },
    { "credits",           0x25 },
};

// Matches main.cpp g_input_state / scene_update(inputs) 12-bit layout:
//   kKbdRemap = { 4(UP), 5(DOWN), 6(LEFT), 7(RIGHT), 2(SEL), 3(START),
//                 8(A), 0(B), 9(X), 1(Y), 10(L), 11(R) }
static const NamedU16 kButtonList[] = {
    { "b",      0x0001 },
    { "y",      0x0002 },
    { "select", 0x0004 },
    { "start",  0x0008 },
    { "up",     0x0010 },
    { "down",   0x0020 },
    { "left",   0x0040 },
    { "right",  0x0080 },
    { "a",      0x0100 },
    { "x",      0x0200 },
    { "l",      0x0400 },
    { "r",      0x0800 },
};

inline bool FindSfx(const char* name, uint8& ch, uint8& id) {
    std::string key = ToLower(name);
    for (const auto& s : kSfxList) {
        if (key == s.name) {
            ch = s.ch;
            id = s.id;
            return true;
        }
    }
    return false;
}

inline bool FindMusic(const char* name, uint8& id) {
    std::string key = ToLower(name);
    for (const auto& m : kMusicList) {
        if (key == m.name) {
            id = m.id;
            return true;
        }
    }
    return false;
}

inline bool FindSprite(const char* name, uint8& id) {
    std::string key = ToLower(name);
    for (const auto& s : kSpriteList) {
        if (key == s.name) {
            id = s.id;
            return true;
        }
    }
    return false;
}

inline uint32 FindBehavior(const char* name) {
    std::string key = ToLower(name);
    for (const auto& b : kBehaviorList) {
        if (key == b.name)
            return b.mask;
    }
    return 0;
}

// Minimal crisp 5x7 ASCII bitmap font (codes 32..95, lowercase mapped to upper)
inline const uint8* Glyph5x7(char c) {
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    static const uint8 kFont[64][7] = {
        {0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // ' '
        {0x04,0x04,0x04,0x04,0x04,0x00,0x04}, // '!'
        {0x0A,0x0A,0x00,0x00,0x00,0x00,0x00}, // '"'
        {0x0A,0x1F,0x0A,0x0A,0x1F,0x0A,0x00}, // '#'
        {0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04}, // '$'
        {0x18,0x19,0x02,0x04,0x08,0x13,0x03}, // '%'
        {0x08,0x14,0x14,0x08,0x15,0x12,0x0D}, // '&'
        {0x04,0x04,0x00,0x00,0x00,0x00,0x00}, // '''
        {0x02,0x04,0x08,0x08,0x08,0x04,0x02}, // '('
        {0x08,0x04,0x02,0x02,0x02,0x04,0x08}, // ')'
        {0x00,0x04,0x15,0x0E,0x15,0x04,0x00}, // '*'
        {0x00,0x04,0x04,0x1F,0x04,0x04,0x00}, // '+'
        {0x00,0x00,0x00,0x00,0x00,0x04,0x08}, // ','
        {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, // '-'
        {0x00,0x00,0x00,0x00,0x00,0x00,0x04}, // '.'
        {0x00,0x01,0x02,0x04,0x08,0x10,0x00}, // '/'
        {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, // '0'
        {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, // '1'
        {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}, // '2'
        {0x1F,0x02,0x04,0x02,0x01,0x11,0x0E}, // '3'
        {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, // '4'
        {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, // '5'
        {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, // '6'
        {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, // '7'
        {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, // '8'
        {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}, // '9'
        {0x00,0x04,0x00,0x00,0x00,0x04,0x00}, // ':'
        {0x00,0x04,0x00,0x00,0x00,0x04,0x08}, // ';'
        {0x02,0x04,0x08,0x10,0x08,0x04,0x02}, // '<'
        {0x00,0x00,0x1F,0x00,0x1F,0x00,0x00}, // '='
        {0x08,0x04,0x02,0x01,0x02,0x04,0x08}, // '>'
        {0x0E,0x11,0x01,0x02,0x04,0x00,0x04}, // '?'
        {0x0E,0x11,0x17,0x15,0x17,0x10,0x0E}, // '@'
        {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, // 'A'
        {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, // 'B'
        {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, // 'C'
        {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}, // 'D'
        {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, // 'E'
        {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, // 'F'
        {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, // 'G'
        {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, // 'H'
        {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, // 'I'
        {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, // 'J'
        {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, // 'K'
        {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, // 'L'
        {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, // 'M'
        {0x11,0x11,0x19,0x15,0x13,0x11,0x11}, // 'N'
        {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, // 'O'
        {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, // 'P'
        {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, // 'Q'
        {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, // 'R'
        {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, // 'S'
        {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, // 'T'
        {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, // 'U'
        {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, // 'V'
        {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, // 'W'
        {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, // 'X'
        {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, // 'Y'
        {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, // 'Z'
        {0x0E,0x08,0x08,0x08,0x08,0x08,0x0E}, // '['
        {0x00,0x10,0x08,0x04,0x02,0x01,0x00}, // '\'
        {0x0E,0x02,0x02,0x02,0x02,0x02,0x0E}, // ']'
        {0x04,0x0A,0x11,0x00,0x00,0x00,0x00}, // '^'
        {0x00,0x00,0x00,0x00,0x00,0x00,0x1F}, // '_'
    };
    if (c < 32 || c > 95) c = '?';
    return kFont[c - 32];
}

inline void DrawRectARGB(uint8* dst, int pitch, int w, int h,
                         int x, int y, int rw, int rh,
                         uint8 r, uint8 g, uint8 b, uint8 a) {
    if (!dst || rw <= 0 || rh <= 0 || a == 0) return;
    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(w, x + rw);
    int y1 = std::min(h, y + rh);
    if (a == 255) {
        uint32 color = 0xFF000000u | (uint32(r) << 16) | (uint32(g) << 8) | uint32(b);
        for (int py = y0; py < y1; ++py) {
            uint32* row = reinterpret_cast<uint32*>(dst + py * pitch);
            for (int px = x0; px < x1; ++px) row[px] = color;
        }
    } else {
        uint32 inv = 255 - a;
        for (int py = y0; py < y1; ++py) {
            uint32* row = reinterpret_cast<uint32*>(dst + py * pitch);
            for (int px = x0; px < x1; ++px) {
                uint32 c = row[px];
                uint32 dr = (c >> 16) & 0xFF;
                uint32 dg = (c >> 8) & 0xFF;
                uint32 db = c & 0xFF;
                uint32 nr = (r * a + dr * inv) / 255;
                uint32 ng = (g * a + dg * inv) / 255;
                uint32 nb = (b * a + db * inv) / 255;
                row[px] = 0xFF000000u | (nr << 16) | (ng << 8) | nb;
            }
        }
    }
}

inline void DrawTextARGB(uint8* dst, int pitch, int w, int h,
                         const char* text, int x, int y,
                         uint8 r, uint8 g, uint8 b, int scale) {
    if (!dst || !text) return;
    if (scale < 1) scale = 1;
    uint32 color = 0xFF000000u | (uint32(r) << 16) | (uint32(g) << 8) | uint32(b);
    int cx = x;
    for (const char* p = text; *p; ++p) {
        if (*p == '\n') {
            cx = x;
            y += 9 * scale;
            continue;
        }
        const uint8* glyph = Glyph5x7(*p);
        for (int gy = 0; gy < 7; ++gy) {
            uint8 bits = glyph[gy];
            for (int gx = 0; gx < 5; ++gx) {
                if (bits & (1u << (4 - gx))) {
                    int px0 = cx + gx * scale;
                    int py0 = y + gy * scale;
                    for (int sy = 0; sy < scale; ++sy) {
                        int py = py0 + sy;
                        if (py < 0 || py >= h) continue;
                        uint32* row = reinterpret_cast<uint32*>(dst + py * pitch);
                        for (int sx = 0; sx < scale; ++sx) {
                            int px = px0 + sx;
                            if (px >= 0 && px < w) row[px] = color;
                        }
                    }
                }
            }
        }
        cx += 6 * scale;
    }
}

// Convert ASCII character to SMW Layer 3 (8x8 2bpp) font tile index.
inline int AsciiToSmwTile(char c) {
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return 0x0A + (c - 'A');
    switch (c) {
        case '.': return 0x24;
        case ',': return 0x25;
        case '*': return 0x26;
        case '-': return 0x27;
        case '!': return 0x28;
        case '?': return 0x29;
        case '>': return 0x2E; // SMW menu cursor tile
        case ':': return 0x78;
        case '/': return 0x27;
        case '_': return 0x27;
        case '(': return 0x24;
        case ')': return 0x24;
        case '[': return 0x24;
        case ']': return 0x24;
        case ' ': return -1;
        default:  return -1;
    }
}

inline uint32 SnesBgr555ToArgb(uint16 bgr) {
    uint32 r = (bgr & 0x1F) * 255 / 31;
    uint32 g = ((bgr >> 5) & 0x1F) * 255 / 31;
    uint32 b = ((bgr >> 10) & 0x1F) * 255 / 31;
    return 0xFF000000u | (r << 16) | (g << 8) | b;
}

// Draw a genuine SMW Layer 3 (2bpp 8x8) tile directly from live PPU VRAM & CGRAM.
// If force_rgb >= 0, draws a bold black outline around the glyph (matching SMW's
// File Select text weight) and fills indices 2/3 with force_rgb.
inline void DrawSmwTileARGB(uint8* dst, int pitch, int w, int h,
                            int tile_id, int x, int y,
                            int palette = 6, bool flip_x = false, bool flip_y = false,
                            int scale = 1, int32 force_rgb = -1) {
    if (!dst || !g_ppu || tile_id < 0 || tile_id >= 0x100) return;
    if (scale < 1) scale = 1;
    uint16 tile_base = ((g_ppu->bgTileAdr >> 8) & 0x0F) * 0x1000;
    uint32 pal_base = static_cast<uint32>(palette & 7) * 4;

    auto put_scaled = [&](int gx, int gy, uint32 color) {
        int px0 = x + gx * scale;
        int py0 = y + gy * scale;
        for (int sy = 0; sy < scale; ++sy) {
            int py = py0 + sy;
            if (py < 0 || py >= h) continue;
            uint32* row = reinterpret_cast<uint32*>(dst + py * pitch);
            for (int sx = 0; sx < scale; ++sx) {
                int px = px0 + sx;
                if (px >= 0 && px < w) row[px] = color;
            }
        }
    };

    if (force_rgb >= 0) {
        // First pass: bold 8-neighbor black outline around every non-transparent pixel.
        for (int ty = 0; ty < 8; ++ty) {
            int src_y = flip_y ? (7 - ty) : ty;
            uint16 row_word = g_ppu->vram[(tile_base + tile_id * 8 + src_y) & 0x7FFF];
            uint8 bp0 = static_cast<uint8>(row_word & 0xFF);
            uint8 bp1 = static_cast<uint8>((row_word >> 8) & 0xFF);
            for (int tx = 0; tx < 8; ++tx) {
                int bit = flip_x ? tx : (7 - tx);
                uint8 ci = ((bp0 >> bit) & 1) | (((bp1 >> bit) & 1) << 1);
                if (ci == 0) continue;
                for (int oy = -1; oy <= 1; ++oy) {
                    for (int ox = -1; ox <= 1; ++ox) {
                        if (ox == 0 && oy == 0) continue;
                        put_scaled(tx + ox, ty + oy, 0xFF000000u);
                    }
                }
            }
        }
    }

    // Second pass: glyph fill (or exact CGRAM palette when force_rgb < 0).
    for (int ty = 0; ty < 8; ++ty) {
        int src_y = flip_y ? (7 - ty) : ty;
        uint16 row_word = g_ppu->vram[(tile_base + tile_id * 8 + src_y) & 0x7FFF];
        uint8 bp0 = static_cast<uint8>(row_word & 0xFF);
        uint8 bp1 = static_cast<uint8>((row_word >> 8) & 0xFF);
        for (int tx = 0; tx < 8; ++tx) {
            int bit = flip_x ? tx : (7 - tx);
            uint8 ci = ((bp0 >> bit) & 1) | (((bp1 >> bit) & 1) << 1);
            if (ci == 0) continue;
            uint32 color;
            if (force_rgb >= 0) {
                color = (ci == 1) ? 0xFF000000u : (0xFF000000u | static_cast<uint32>(force_rgb));
            } else {
                color = SnesBgr555ToArgb(g_ppu->cgram[(pal_base + ci) & 0xFF]);
            }
            put_scaled(tx, ty, color);
        }
    }
}

// Draw text using genuine SMW Layer 3 8x8 font tiles from live PPU VRAM & CGRAM.
inline void DrawSmwTextARGB(uint8* dst, int pitch, int w, int h,
                            const char* text, int x, int y,
                            int palette = 6, int scale = 1, int32 force_rgb = -1) {
    if (!dst || !text || !g_ppu) return;
    if (scale < 1) scale = 1;
    int cx = x;
    int cy = y;
    for (const char* p = text; *p; ++p) {
        if (*p == '\n') {
            cx = x;
            cy += 8 * scale;
            continue;
        }
        int tile_id = AsciiToSmwTile(*p);
        if (tile_id >= 0) {
            DrawSmwTileARGB(dst, pitch, w, h, tile_id, cx, cy, palette, false, false, scale, force_rgb);
        }
        cx += 8 * scale;
    }
}

} // namespace LuaConstants
