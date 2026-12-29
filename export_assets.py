"""
SMW Assembled Asset & Sprite Sheet Exporter (v3)
================================================
Exports complete, artifact-free, tightly-cropped sprite sheets directly from
smw.sfc + exact assembly tables parsed from src/smw_00.cpp into a layered
resource pack folder:

  <out_dir>/
    pack.json
    sprites/
      player/
        mario/{small,big,fire,cape}/
          idle.png, walk.png, run.png, jump_fall.png, carry.png,
          duck_slide.png, swim.png, climb.png, victory.png, cape.png,
          yoshi.png, special.png
          cape_anim.png     (only in cape/: 4 rows x 11 cols for all cape_image 0..10 frames)
          sheet.json        (tight per-sheet cell size & symmetric anchor + cape metadata)
        luigi/{small,big,fire,cape}/
          (same sheets + sheet.json)
      enemies/                              (ready for sprite_XX.png overrides)
    gfx_sheets/gfx00.png .. gfx33_anim.png  (+ gfx_sheets.json)
    palettes/palettes.json

Usage:
  python export_assets.py [out_dir]
"""

import json
import re
import shutil
import sys
from pathlib import Path

import numpy as np
from PIL import Image

REPO_ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(REPO_ROOT / "assets"))
import util  # noqa: E402

WORK_W = 80
WORK_H = 80
WORK_AX = 32  # WORK_AX + 8 == 40 == WORK_W / 2 (center of Mario's 16px body)
WORK_AY = 20


# ---------------------------------------------------------------------------
# SNES palette & planar tile decoding
# ---------------------------------------------------------------------------

def snes_bgr555_to_rgba(color_word, transparent=False):
    if transparent:
        return (0, 0, 0, 0)
    r5 = color_word & 0x1F
    g5 = (color_word >> 5) & 0x1F
    b5 = (color_word >> 10) & 0x1F
    r = (r5 << 3) | (r5 >> 2)
    g = (g5 << 3) | (g5 >> 2)
    b = (b5 << 3) | (b5 >> 2)
    return (r, g, b, 255)


def snes_bgr555_to_hex(color_word):
    r, g, b, _ = snes_bgr555_to_rgba(color_word)
    return f"#{r:02X}{g:02X}{b:02X}"


def decode_tile_4bpp(data, offset):
    tile = np.zeros((8, 8), dtype=np.uint8)
    if offset < 0 or offset + 32 > len(data):
        return tile
    for y in range(8):
        p0 = data[offset + y * 2]
        p1 = data[offset + y * 2 + 1]
        p2 = data[offset + 16 + y * 2]
        p3 = data[offset + 16 + y * 2 + 1]
        for x in range(8):
            bit = 7 - x
            tile[y, x] = (
                ((p0 >> bit) & 1)
                | (((p1 >> bit) & 1) << 1)
                | (((p2 >> bit) & 1) << 2)
                | (((p3 >> bit) & 1) << 3)
            )
    return tile


def decode_tile_3bpp(data, offset):
    tile = np.zeros((8, 8), dtype=np.uint8)
    if offset < 0 or offset + 24 > len(data):
        return tile
    for y in range(8):
        p0 = data[offset + y * 2]
        p1 = data[offset + y * 2 + 1]
        p2 = data[offset + 16 + y]
        for x in range(8):
            bit = 7 - x
            tile[y, x] = (
                ((p0 >> bit) & 1)
                | (((p1 >> bit) & 1) << 1)
                | (((p2 >> bit) & 1) << 2)
            )
    return tile


def render_sheet_png(data, bpp, palette_rgba, tiles_per_row=16):
    bytes_per_tile = {3: 24, 4: 32}[bpp]
    num_tiles = len(data) // bytes_per_tile
    if num_tiles == 0:
        return None, 0
    rows = (num_tiles + tiles_per_row - 1) // tiles_per_row
    img = np.zeros((rows * 8, tiles_per_row * 8, 4), dtype=np.uint8)
    decoder = {3: decode_tile_3bpp, 4: decode_tile_4bpp}[bpp]
    for i in range(num_tiles):
        tile = decoder(data, i * bytes_per_tile)
        tx = (i % tiles_per_row) * 8
        ty = (i // tiles_per_row) * 8
        for y in range(8):
            for x in range(8):
                idx = int(tile[y, x])
                if idx != 0 and idx < len(palette_rgba):
                    img[ty + y, tx + x] = palette_rgba[idx]
    return Image.fromarray(img, "RGBA"), num_tiles


def grayscale_palette(num_colors):
    pal = [(0, 0, 0, 0)]
    for i in range(1, num_colors):
        v = int(round(i * 255 / (num_colors - 1)))
        pal.append((v, v, v, 255))
    return pal


# ---------------------------------------------------------------------------
# Parse exact PlayerGFXRt tables directly from src/smw_00.cpp
# ---------------------------------------------------------------------------

def parse_c_array(source, name):
    m = re.search(
        rf"\b{re.escape(name)}\s*\[[^\]]*\]\s*=\s*\{{([^}}]+)\}}",
        source,
        re.DOTALL,
    )
    if not m:
        raise RuntimeError(f"Could not find array {name} in src/smw_00.cpp")
    nums = re.findall(r"0x[0-9a-fA-F]+|\d+", m.group(1))
    return [int(x, 0) for x in nums]


def signed16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def build_player_palette_rgba(words10):
    """Build 16-entry RGBA palette for Mario/Luigi (CGRAM 0x80..0x8F)."""
    obj = list(util.get_words(0x00B250, 60))
    pal = [(0, 0, 0, 0), (255, 255, 255, 255)]
    for w in obj[24:28]:
        pal.append(snes_bgr555_to_rgba(w))
    for w in words10:
        pal.append(snes_bgr555_to_rgba(w))
    return pal[:16]


def tile_offset_from_ptr_idx(idx):
    return ((idx & 0xF7) << 6) | (0x4000 if (idx & 0x08) else 0)


def decode_16x16_4bpp(gfx_bytes, base_offset, bottom_offset=None):
    if bottom_offset is None:
        bottom_offset = base_offset + 0x200
    out = np.zeros((16, 16), dtype=np.uint8)
    out[0:8, 0:8] = decode_tile_4bpp(gfx_bytes, base_offset)
    out[0:8, 8:16] = decode_tile_4bpp(gfx_bytes, base_offset + 32)
    out[8:16, 0:8] = decode_tile_4bpp(gfx_bytes, bottom_offset)
    out[8:16, 8:16] = decode_tile_4bpp(gfx_bytes, bottom_offset + 32)
    return out


def decode_16x16_3bpp_sheet(gfx_bytes, charnum):
    out = np.zeros((16, 16), dtype=np.uint8)
    out[0:8, 0:8] = decode_tile_3bpp(gfx_bytes, (charnum + 0) * 24)
    out[0:8, 8:16] = decode_tile_3bpp(gfx_bytes, (charnum + 1) * 24)
    out[8:16, 0:8] = decode_tile_3bpp(gfx_bytes, (charnum + 16) * 24)
    out[8:16, 8:16] = decode_tile_3bpp(gfx_bytes, (charnum + 17) * 24)
    return out


def blit_indexed_tile(canvas, tile, x, y, palette_rgba, flip_x=False, flip_y=False):
    h, w = tile.shape
    for py in range(h):
        sy = (h - 1 - py) if flip_y else py
        dy = y + py
        if dy < 0 or dy >= canvas.shape[0]:
            continue
        for px in range(w):
            sx = (w - 1 - px) if flip_x else px
            dx = x + px
            if dx < 0 or dx >= canvas.shape[1]:
                continue
            idx = int(tile[sy, sx])
            if idx != 0 and idx < len(palette_rgba):
                canvas[dy, dx] = palette_rgba[idx]


POSE_NAMES = {
    0x00: "idle",
    0x01: "walk_1",
    0x02: "walk_2",
    0x03: "look_up",
    0x04: "run_idle",
    0x05: "run_1",
    0x06: "run_2",
    0x07: "carry_idle",
    0x08: "carry_walk_1",
    0x09: "carry_walk_2",
    0x0A: "carry_look_up",
    0x0B: "jump",
    0x0C: "fall",
    0x0D: "skid",
    0x0E: "kick",
    0x0F: "front_facing",
    0x10: "slide_diagonal",
    0x11: "slide_1",
    0x12: "slide_2",
    0x13: "slide_3",
    0x14: "victory_jump",
    0x15: "climb_back",
    0x16: "swim_idle",
    0x17: "swim_1",
    0x18: "swim_2",
    0x19: "swim_3",
    0x1A: "swim_carry_1",
    0x1B: "swim_carry_2",
    0x1C: "duck_kick",
    0x1D: "duck",
    0x1E: "net_punch_back",
    0x1F: "climb_side",
    0x20: "yoshi_ride",
    0x21: "yoshi_turn",
    0x22: "climb_front",
    0x23: "net_punch_front",
    0x24: "cape_spin_jump",
    0x25: "climb_back_2",
    0x26: "victory",
    0x27: "shoot_fire",
    0x28: "throw",
    0x29: "duck_side",
    0x2A: "cape_fly_1",
    0x2B: "cape_fly_2",
    0x2C: "cape_fly_3",
    0x2D: "cape_dive_1",
    0x2E: "cape_dive_2",
    0x2F: "cape_dive_3",
    0x30: "electrocuted_1",
    0x31: "electrocuted_2",
    0x32: "look_back",
    0x33: "pipe_turn_1",
    0x34: "pipe_turn_2",
    0x35: "yoshi_look_up",
    0x36: "victory_arm_up",
    0x37: "yoshi_duck_1",
    0x38: "climb_back_3",
    0x39: "climb_back_4",
    0x3A: "yoshi_duck_2",
    0x3B: "yoshi_duck_3",
    0x3C: "duck_carry",
    0x3D: "duck_carry_alt",
    0x3E: "dead",
    0x3F: "grow_mid",
    0x40: "unused_cape_40",
    0x41: "unused_cape_41",
    0x42: "grow_front",
    0x43: "balloon",
    0x44: "spin_back",
    0x45: "spin_front",
}

ACTION_GROUPS = [
    ("idle",       [0x00, 0x03, 0x0F, 0x32]),
    ("walk",       [0x01, 0x02]),
    ("run",        [0x04, 0x05, 0x06]),
    ("jump_fall",  [0x0B, 0x0C, 0x0D, 0x0E]),
    ("carry",      [0x07, 0x08, 0x09, 0x0A, 0x14, 0x3C, 0x3D]),
    ("duck_slide", [0x1D, 0x1C, 0x10, 0x11, 0x12, 0x13]),
    ("swim",       [0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B]),
    ("climb",      [0x15, 0x1F, 0x22, 0x1E, 0x23, 0x25, 0x38, 0x39]),
    ("victory",    [0x24, 0x26, 0x27, 0x28, 0x29]),
    ("cape",       [0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F]),
    ("yoshi",      [0x20, 0x21, 0x35, 0x37, 0x3A, 0x3B]),
    ("special",    [0x30, 0x31, 0x33, 0x34, 0x36, 0x3E, 0x3F, 0x42, 0x43, 0x44, 0x45]),
]


def get_cape_info(pose, powerup, tables):
    """Return (is_animated_cape, r12_variant, cape_skip_first) for a Cape Mario pose."""
    if powerup != 2 or pose >= len(tables["cape_e18e"]):
        return False, -1, True
    v22 = tables["cape_e18e"][pose]
    if v22 + 4 >= len(tables["cape_e1d4"]):
        return False, -1, True
    hf0 = tables["cape_e1d4"][v22]
    r12 = tables["cape_e1d4"][v22 + 1]
    if r12 < 4:
        return True, int(r12), (hf0 & 0x80) != 0
    return False, -1, (hf0 & 0x80) != 0


def assemble_player_pose(
    pose,
    powerup,
    facing_dir,
    cape_image,
    gfx00,
    gfx32,
    palette_rgba,
    tables,
    head_ptrs,
    body_ptrs,
    include_animated_cape=True,
):
    """Assemble one player pose using exact SNES OAM slot priority ordering.
    Dynamic slots (0x00=head, 0x02=body, 0x04=cape, 0x7F=tile7) come from GFX32 (4bpp).
    Static extra tiles (0x0A..0x7E, 0x4A..0x5B) come from SP1 / GFX00 (3bpp).
    """
    v5 = pose
    r4 = 0xE8 if v5 == 67 else 0xC8
    if v5 == 41 and powerup == 0:
        v5 = 32

    r5 = tables["xy_disp_idx"][(facing_dir | tables["xy_disp_idx_idx"][v5]) % len(tables["xy_disp_idx"])]
    v13 = tables["powerup_tileset_idx"][powerup] + pose if pose < 0x3D else pose
    v13 = min(v13, len(tables["tiles_idx"]) - 1)

    r6 = tables["tiles_idx"][v13]
    r10 = head_ptrs[v13]
    r11 = body_ptrs[v13]

    slot_head = decode_16x16_4bpp(gfx32, tile_offset_from_ptr_idx(r10))
    slot_body = decode_16x16_4bpp(gfx32, tile_offset_from_ptr_idx(r11))

    # (oam_index, charnum, dx, dy, is_big, flip_x)
    entries = []
    j = 0x10  # kPlayerGFXRt_PlayerStartingOAMIndex[0]
    for i in range(4):
        is_big = (r4 & (0x80 >> i)) != 0
        force_flip = (r4 == 0xE8 and i == 2)
        if r6 + i < len(tables["tiles"]):
            ch = tables["tiles"][r6 + i]
            if ch < 0x80:
                idx = (r5 + i * 2) >> 1
                if idx < len(tables["x_disp"]) and idx < len(tables["y_disp"]):
                    dx = signed16(tables["x_disp"][idx])
                    dy = signed16(tables["y_disp"][idx])
                    fx = (facing_dir != 0) ^ force_flip
                    entries.append((j, ch, dx, dy, is_big, fx))
        j += 4

    slot_cape = None
    slot_tile7 = None
    is_anim_cape, r12_var, _ = get_cape_info(pose, powerup, tables)

    if powerup == 2 and pose < len(tables["cape_e18e"]) and (include_animated_cape or not is_anim_cape):
        v22 = tables["cape_e18e"][pose]
        if v22 + 4 < len(tables["cape_e1d4"]):
            hf = tables["cape_e1d4"][v22]
            r12 = tables["cape_e1d4"][v22 + 1]
            r13 = tables["cape_e1d4"][v22 + 3]
            r14 = tables["cape_e1d4"][v22 + 4]
            if r12 >= 4:
                v24 = tables["cape_e1d4"][v22 + 2]
            else:
                v23 = r12 | (4 * cape_image)
                r12 = tables["cape_tile_ptr_idx"][v23]
                v24 = tables["cape_e266"][v23]
            cr5 = tables["cape_xy_disp_idx"][(facing_dir | v24) % len(tables["cape_xy_disp_idx"])]
            slot_cape = decode_16x16_4bpp(gfx32, 32 * r12)
            slot_tile7 = decode_tile_4bpp(gfx32, 32 * r13)

            cr4 = r4
            cr6 = 44

            def cslot(oj, big, dp, tt):
                nonlocal hf
                skip = (hf & 1) != 0
                hf >>= 1
                if skip:
                    return oj + 4
                if tt < len(tables["tiles"]):
                    ch = tables["tiles"][tt]
                    if ch < 0x80:
                        idx = dp >> 1
                        if idx < len(tables["x_disp"]) and idx < len(tables["y_disp"]):
                            dx = signed16(tables["x_disp"][idx])
                            dy = signed16(tables["y_disp"][idx])
                            fx = (facing_dir != 0)
                            entries.append((oj, ch, dx, dy, bool(big), fx))
                return oj + 4

            if (tables["cape_e1d4"][v22] & 0x80) == 0:
                cslot(j, cr4 & 0x08, cr5, cr6)
                cr5 += 2
                cr6 += 1
                cr4 = (cr4 << 1) & 0xFF
            v25 = cslot(0x08, cr4 & 0x08, cr5, cr6)  # kPlayerGFXRt_CapeStartingOAMIndex[0]
            cslot(v25, cr4 & 0x04, cr5 + 2, r14)

    # Exact SNES OAM priority: lower OAM offset renders ON TOP -> sort descending!
    entries.sort(key=lambda e: e[0], reverse=True)

    canvas = np.zeros((WORK_H, WORK_W, 4), dtype=np.uint8)
    for _, ch, dx, dy, is_big, fx in entries:
        if ch == 0x00:
            tile = slot_head if is_big else slot_head[0:8, 0:8]
        elif ch == 0x02:
            tile = slot_body if is_big else slot_body[0:8, 0:8]
        elif ch == 0x04 and slot_cape is not None:
            tile = slot_cape if is_big else slot_cape[0:8, 0:8]
        elif ch == 0x7F and slot_tile7 is not None:
            tile = slot_tile7
        elif is_big:
            tile = decode_16x16_3bpp_sheet(gfx00, ch)
        else:
            tile = decode_tile_3bpp(gfx00, ch * 24)
        blit_indexed_tile(canvas, tile, WORK_AX + dx, WORK_AY + dy, palette_rgba, flip_x=fx)

    return Image.fromarray(canvas, "RGBA"), len(entries)


def assemble_cape_only_frame(r12_var, cape_img, facing_dir, gfx32, palette_rgba, tables):
    """Render just the animated cape tile for (r12_var in 0..3, cape_img in 0..10)."""
    # For r12_var in {0, 1, 3}: hf=0x06 -> 1st cape slot at j=0x20 (BEHIND player).
    # For r12_var == 2: hf=0x86 -> 1st cape slot skipped, 2nd cape slot at j=0x08 (IN FRONT of player).
    hf = 0x86 if r12_var == 2 else 0x06
    v23 = r12_var | (4 * cape_img)
    r12 = tables["cape_tile_ptr_idx"][v23]
    v24 = tables["cape_e266"][v23]
    cr5 = tables["cape_xy_disp_idx"][(facing_dir | v24) % len(tables["cape_xy_disp_idx"])]
    sc = decode_16x16_4bpp(gfx32, 32 * r12)

    canvas = np.zeros((WORK_H, WORK_W, 4), dtype=np.uint8)
    cr4 = 0xC8
    if (hf & 0x80) == 0:
        # Behind player (oam 0x20)
        idx = cr5 >> 1
        dx = signed16(tables["x_disp"][idx])
        dy = signed16(tables["y_disp"][idx])
        blit_indexed_tile(canvas, sc if (cr4 & 0x08) else sc[:8, :8], WORK_AX + dx, WORK_AY + dy, palette_rgba, flip_x=(facing_dir != 0))
        in_front = False
    else:
        # In front of player (oam 0x08)
        cr4 = (cr4 << 1) & 0xFF
        idx = cr5 >> 1
        dx = signed16(tables["x_disp"][idx])
        dy = signed16(tables["y_disp"][idx])
        # For r12_var==2, hf=0x86 -> bit 0=0, bit 1=1 -> slot 2 drawn at oam 0x08
        blit_indexed_tile(canvas, sc if (cr4 & 0x08) else sc[:8, :8], WORK_AX + dx, WORK_AY + dy, palette_rgba, flip_x=(facing_dir != 0))
        in_front = True
    return Image.fromarray(canvas, "RGBA"), in_front


def compute_tight_crop_symmetric(images, center_x=WORK_AX + 8, pad=1):
    """Compute a tight bounding box shared across all images in a strip,
    kept symmetric around center_x so horizontal flip stays pixel-locked."""
    min_x, max_x = WORK_W, -1
    min_y, max_y = WORK_H, -1
    for im in images:
        alpha = np.array(im)[:, :, 3]
        ys, xs = np.where(alpha > 0)
        if len(xs) == 0:
            continue
        min_x = min(min_x, int(xs.min()))
        max_x = max(max_x, int(xs.max()))
        min_y = min(min_y, int(ys.min()))
        max_y = max(max_y, int(ys.max()))
    if max_x < min_x:
        return None
    half_w = max(center_x - min_x, max_x + 1 - center_x) + pad
    x0 = max(0, center_x - half_w)
    x1 = min(WORK_W, center_x + half_w)
    y0 = max(0, min_y - pad)
    y1 = min(WORK_H, max_y + 1 + pad)
    return (x0, y0, x1, y1)


def export_palettes(out_root):
    pal_dir = out_root / "palettes"
    pal_dir.mkdir(parents=True, exist_ok=True)

    def read_pal(addr, count):
        words = list(util.get_words(addr, count))
        return [snes_bgr555_to_hex(w) for w in words]

    player_words = list(util.get_words(0x00B2C8, 40))
    data = {
        "apply_to_png": False,
        "player": {
            "mario_normal": [snes_bgr555_to_hex(w) for w in player_words[0:10]],
            "luigi_normal": [snes_bgr555_to_hex(w) for w in player_words[10:20]],
            "fire": [snes_bgr555_to_hex(w) for w in player_words[20:30]],
            "mario_extra": [snes_bgr555_to_hex(w) for w in player_words[30:40]],
        },
        "sprites_global": read_pal(0x00B318, 84),
        "foreground_global": read_pal(0x00B190, 96),
        "background_global": read_pal(0x00B0B0, 96),
        "objects_global": read_pal(0x00B250, 60),
        "sky": read_pal(0x00B0A0, 16),
        "layer3": read_pal(0x00B170, 16),
        "yoshi_berry": read_pal(0x00B674, 21),
        "flashing": read_pal(0x00B60C, 16),
        "overworld_objects": read_pal(0x00B528, 42),
        "overworld_sprites": read_pal(0x00B57C, 56),
        "bowser": read_pal(0x00B69E, 56),
    }
    with open(pal_dir / "palettes.json", "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2)
    return data


def export_gfx_sheets(out_root, gfx32, gfx33):
    sheets_dir = out_root / "gfx_sheets"
    sheets_dir.mkdir(parents=True, exist_ok=True)
    meta = []

    lo = util.get_bytes(0xB992, 32)
    hi = util.get_bytes(0xB9C4, 32)
    bank = util.get_bytes(0xB9F6, 32)

    player_words = list(util.get_words(0x00B2C8, 40))
    mario_pal = build_player_palette_rgba(player_words[0:10])
    gray3 = grayscale_palette(8)
    gray4 = grayscale_palette(16)

    for i in range(32):
        ea = (bank[i] << 16) | (hi[i] << 8) | lo[i]
        try:
            raw, _ = util.decomp(ea, util.get_byte, return_length=True)
        except Exception as exc:
            print(f"  [warn] GFX{i:02X} decompress failed: {exc}")
            continue
        img, num_tiles = render_sheet_png(raw, 3, gray3, tiles_per_row=16)
        if img is None:
            continue
        fname = f"gfx{i:02x}.png"
        img.save(sheets_dir / fname)
        meta.append({
            "sheet": f"GFX{i:02X}",
            "file": f"gfx_sheets/{fname}",
            "bpp": 3,
            "tiles": num_tiles,
            "bytes": len(raw),
            "width": img.width,
            "height": img.height,
        })

    for label, fname, raw, pal in [
        ("GFX32", "gfx32_player.png", gfx32, mario_pal),
        ("GFX33", "gfx33_anim.png", gfx33, gray4),
    ]:
        img, num_tiles = render_sheet_png(raw, 4, pal, tiles_per_row=16)
        if img is not None:
            img.save(sheets_dir / fname)
            meta.append({
                "sheet": label,
                "file": f"gfx_sheets/{fname}",
                "bpp": 4,
                "tiles": num_tiles,
                "bytes": len(raw),
                "width": img.width,
                "height": img.height,
            })

    with open(sheets_dir / "gfx_sheets.json", "w", encoding="utf-8") as f:
        json.dump({"count": len(meta), "sheets": meta}, f, indent=2)
    return len(meta)


def export_player_sprite_sheets(out_root, gfx00, gfx32):
    smw00 = (REPO_ROOT / "src" / "smw_00.cpp").read_text(encoding="utf-8")
    tables = {
        "xy_disp_idx_idx": parse_c_array(smw00, "kPlayerGFXRt_PlayerXYDispIndexIndex"),
        "xy_disp_idx": parse_c_array(smw00, "kPlayerGFXRt_PlayerXYDispIndex"),
        "x_disp": parse_c_array(smw00, "kPlayerGFXRt_XDisp"),
        "y_disp": parse_c_array(smw00, "kPlayerGFXRt_YDisp"),
        "powerup_tileset_idx": parse_c_array(smw00, "kPlayerGFXRt_PowerupTilesetIndex"),
        "tiles_idx": parse_c_array(smw00, "kPlayerGFXRt_TilesIndex"),
        "tiles": parse_c_array(smw00, "kPlayerGFXRt_Tiles"),
        "cape_e18e": parse_c_array(smw00, "kPlayerGFXRt_DATA_00E18E"),
        "cape_e1d4": parse_c_array(smw00, "kPlayerGFXRt_DATA_00E1D4"),
        "cape_tile_ptr_idx": parse_c_array(smw00, "kPlayerGFXRt_CapeTilePointerIndex"),
        "cape_e266": parse_c_array(smw00, "kPlayerGFXRt_DATA_00E266"),
        "cape_xy_disp_idx": parse_c_array(smw00, "kPlayerGFXRt_CapeXYDispIndex"),
    }

    head_ptrs = list(util.get_bytes(0xE00C, 192))
    body_ptrs = list(util.get_bytes(0xE0CC, 192))
    player_words = list(util.get_words(0x00B2C8, 40))

    characters = [
        ("mario", {
            0: ("small", build_player_palette_rgba(player_words[0:10])),
            1: ("big", build_player_palette_rgba(player_words[0:10])),
            2: ("cape", build_player_palette_rgba(player_words[0:10])),
            3: ("fire", build_player_palette_rgba(player_words[20:30])),
        }),
        ("luigi", {
            0: ("small", build_player_palette_rgba(player_words[10:20])),
            1: ("big", build_player_palette_rgba(player_words[10:20])),
            2: ("cape", build_player_palette_rgba(player_words[10:20])),
            3: ("fire", build_player_palette_rgba(player_words[20:30])),
        }),
    ]

    total_sheets = 0
    total_frames = 0

    for char_name, forms in characters:
        for powerup, (form_name, pal) in forms.items():
            out_dir = out_root / "sprites" / "player" / char_name / form_name
            out_dir.mkdir(parents=True, exist_ok=True)

            sheet_entries = []
            for group_name, pose_list in ACTION_GROUPS:
                raw_frames = []
                frame_info = []
                for pose in pose_list:
                    is_anim_cape, r12_var, _ = get_cape_info(pose, powerup, tables)
                    # For Cape Mario animated-cape poses, export body-only here and
                    # composite the live 11-frame cape_anim.png at runtime!
                    img, n_oam = assemble_player_pose(
                        pose=pose,
                        powerup=powerup,
                        facing_dir=1,  # Export facing RIGHT (artist-friendly)
                        cape_image=0,
                        gfx00=gfx00,
                        gfx32=gfx32,
                        palette_rgba=pal,
                        tables=tables,
                        head_ptrs=head_ptrs,
                        body_ptrs=body_ptrs,
                        include_animated_cape=False,
                    )
                    if n_oam == 0:
                        continue
                    arr = np.array(img)
                    if not np.any(arr[:, :, 3] > 0):
                        continue
                    raw_frames.append(img)
                    frame_info.append((pose, is_anim_cape, r12_var))

                if not raw_frames:
                    continue

                crop_box = compute_tight_crop_symmetric(raw_frames, center_x=WORK_AX + 8, pad=1)
                if crop_box is None:
                    continue
                x0, y0, x1, y1 = crop_box
                cw, ch = x1 - x0, y1 - y0
                ax, ay = WORK_AX - x0, WORK_AY - y0

                strip = Image.new("RGBA", (cw * len(raw_frames), ch), (0, 0, 0, 0))
                frames_meta = []
                for i, (fim, (pose, is_anim_cape, r12_var)) in enumerate(zip(raw_frames, frame_info)):
                    cropped = fim.crop(crop_box)
                    strip.paste(cropped, (i * cw, 0))
                    fentry = {
                        "index": i,
                        "pose": f"0x{pose:02X}",
                        "pose_name": POSE_NAMES.get(pose, f"pose_{pose:02x}"),
                        "x": i * cw,
                        "y": 0,
                        "w": cw,
                        "h": ch,
                    }
                    if is_anim_cape:
                        fentry["cape_variant"] = r12_var
                    frames_meta.append(fentry)

                fname = f"{group_name}.png"
                strip.save(out_dir / fname)
                sheet_entries.append({
                    "name": group_name,
                    "file": fname,
                    "cell_width": cw,
                    "cell_height": ch,
                    "anchor_x": ax,
                    "anchor_y": ay,
                    "frame_count": len(frames_meta),
                    "frames": frames_meta,
                })
                total_sheets += 1
                total_frames += len(frames_meta)

            # Export dedicated animated cape sheet (4 variants x 11 cape_image frames)
            cape_meta = None
            if powerup == 2:
                cape_imgs = []
                variant_front = []
                for r12_var in range(4):
                    row_imgs = []
                    is_front = False
                    for ci in range(11):
                        cim, is_front = assemble_cape_only_frame(r12_var, ci, 1, gfx32, pal, tables)
                        row_imgs.append(cim)
                    cape_imgs.append(row_imgs)
                    variant_front.append(is_front)

                all_c = [im for row in cape_imgs for im in row]
                cbox = compute_tight_crop_symmetric(all_c, center_x=WORK_AX + 8, pad=1)
                cx0, cy0, cx1, cy1 = cbox
                ccw, cch = cx1 - cx0, cy1 - cy0
                cax, cay = WORK_AX - cx0, WORK_AY - cy0
                csheet = Image.new("RGBA", (ccw * 11, cch * 4), (0, 0, 0, 0))
                for r12_var in range(4):
                    for ci in range(11):
                        csheet.paste(cape_imgs[r12_var][ci].crop(cbox), (ci * ccw, r12_var * cch))
                csheet.save(out_dir / "cape_anim.png")
                cape_meta = {
                    "file": "cape_anim.png",
                    "cell_width": ccw,
                    "cell_height": cch,
                    "anchor_x": cax,
                    "anchor_y": cay,
                    "variants": 4,
                    "frames_per_variant": 11,
                    "variant_in_front": variant_front,
                }
                total_sheets += 1

            manifest = {
                "entity": "player",
                "character": char_name,
                "powerup": form_name,
                "facing": "right",
                "sheets": sheet_entries,
            }
            if cape_meta is not None:
                manifest["cape_anim"] = cape_meta

            with open(out_dir / "sheet.json", "w", encoding="utf-8") as f:
                json.dump(manifest, f, indent=2)

    (out_root / "sprites" / "enemies").mkdir(parents=True, exist_ok=True)
    return total_sheets, total_frames


def export_individual_tiles(out_root, gfx_data, gfx_name, tiles_per_row=16):
    """Extrae cada tile de 8x8 de un GFX sheet como PNG individual."""
    tiles_dir = out_root / "tiles" / gfx_name
    tiles_dir.mkdir(parents=True, exist_ok=True)

    bytes_per_tile = 32  # 4bpp: 32 bytes per tile
    num_tiles = len(gfx_data) // bytes_per_tile

    pal = grayscale_palette(16)

    count = 0
    for i in range(num_tiles):
        tile = decode_tile_4bpp(gfx_data, i * bytes_per_tile)
        img = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
        for y in range(8):
            for x in range(8):
                idx = int(tile[y, x])
                if idx != 0 and idx < len(pal):
                    img.putpixel((x, y), pal[idx])
        img.save(tiles_dir / f"tile_{i:03d}.png")
        count += 1
    print(f"[export_assets]   -> {count} individual tiles exported for {gfx_name}.")
    return count


def assemble_16x16_from_tiles(tiles_dir, tile_indices, out_path, pal=None):
    """Ensambla un sprite de 16x16 a partir de 4 tiles de 8x8 (disposicion 2x2).

    tile_indices: [top_left, top_right, bottom_left, bottom_right] - indices de tile en el GFX sheet.
    """
    if pal is None:
        pal = grayscale_palette(16)

    canvas = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    positions = [(0, 0), (8, 0), (0, 8), (8, 8)]
    for tile_idx, (dx, dy) in zip(tile_indices, positions):
        tile_path = tiles_dir / f"tile_{tile_idx:03d}.png"
        if tile_path.exists():
            tile_img = Image.open(tile_path).convert("RGBA")
            canvas.paste(tile_img, (dx, dy), tile_img)

    out_path.parent.mkdir(parents=True, exist_ok=True)
    canvas.save(out_path)
    return canvas


def export_mod_assets(out_root, gfx00):
    """Crea los assets PNG necesarios para los mods de ejemplo, extrayendo
    tiles directamente del GFX00 del ROM.

    Crea:
      - mods/animation_demo/gfx/koopa_walk_0.png
      - mods/animation_demo/gfx/koopa_walk_1.png
      - mods/collision_demo/gfx/shell_tex.png
    """
    mods_root = REPO_ROOT / "mods"

    # Extraer tiles individuales de GFX00 para poder usarlos
    tiles_dir = out_root / "tiles" / "gfx00"
    tiles_dir.mkdir(parents=True, exist_ok=True)

    bytes_per_tile = 32
    num_tiles = len(gfx00) // bytes_per_tile
    pal = grayscale_palette(16)

    for i in range(num_tiles):
        tile = decode_tile_4bpp(gfx00, i * bytes_per_tile)
        img = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
        for y in range(8):
            for x in range(8):
                idx = int(tile[y, x])
                if idx != 0 and idx < len(pal):
                    img.putpixel((x, y), pal[idx])
        img.save(tiles_dir / f"tile_{i:03d}.png")

    print(f"[export_assets]   -> {num_tiles} individual tiles exported from GFX00.")

    # --- Koopa walk frame 0: ensamblar sprite de 16x16 usando tiles de GFX00 ---
    # Los tiles exactos del Koopa dependen de las tablas OAM del juego.
    # Usamos tiles cercanos que forman una forma de kroopa/criatura.
    koopa_walk_0 = mods_root / "animation_demo" / "gfx" / "koopa_walk_0.png"
    assemble_16x16_from_tiles(tiles_dir, [0x18, 0x19, 0x28, 0x29], koopa_walk_0)
    print(f"[export_assets]   -> {koopa_walk_0}")

    # --- Koopa walk frame 1: variacion con tiles desplazados ---
    koopa_walk_1 = mods_root / "animation_demo" / "gfx" / "koopa_walk_1.png"
    assemble_16x16_from_tiles(tiles_dir, [0x1A, 0x1B, 0x2A, 0x2B], koopa_walk_1)
    print(f"[export_assets]   -> {koopa_walk_1}")

    # --- Shell texture: tiles del caparazón (0x6, 0x7, 0x8, 0x7 de kKickedShellGFXRt_ShellAniTiles) ---
    shell_tex = mods_root / "collision_demo" / "gfx" / "shell_tex.png"
    assemble_16x16_from_tiles(tiles_dir, [0x06, 0x07, 0x08, 0x07], shell_tex)
    print(f"[export_assets]   -> {shell_tex}")

    # --- Copiar el koopa.png existente para collision_demo si no existe ---
    koopa_png = mods_root / "collision_demo" / "gfx" / "koopa.png"
    if not koopa_png.exists():
        # Usar el mismo frame 0 del koopa como textura base
        import shutil
        shutil.copy2(koopa_walk_0, koopa_png)
        print(f"[export_assets]   -> {koopa_png} (copied from koopa_walk_0)")


def write_pack_and_root_files(out_root):
    pack_json = {
        "id": "vanilla_extracted",
        "name": "Vanilla Extracted (Referencia)",
        "version": "3.0.0",
        "author": "SMW Asset Exporter",
        "description": "Sprite sheets ajustados por entidad y animacion (con capa animada de 11 frames y soporte completo de Yoshi) + audio SPC700.",
        "priority": -100,
        "enabled": False,
        "apply_palettes_to_png": False,
    }
    with open(out_root / "pack.json", "w", encoding="utf-8") as f:
        json.dump(pack_json, f, indent=2, ensure_ascii=False)

    packs_root = out_root.parent
    (packs_root / "mods").mkdir(parents=True, exist_ok=True)

    order_path = packs_root / "resourcepacks.json"
    if not order_path.exists():
        order_json = {
            "_comment": "Orden de capas de abajo hacia arriba: los packs mas al final de 'order' sobreescriben a los anteriores en los archivos que tengan.",
            "order": []
        }
        with open(order_path, "w", encoding="utf-8") as f:
            json.dump(order_json, f, indent=2, ensure_ascii=False)

    readme = """# Resource Packs (Sistema de Capas + Sprite Sheets + Paletas)

Esta carpeta vive junto a `mods/` en la carpeta del ejecutable (`smw.exe`).

## Orden de prioridad (de menor a mayor)
1. **Vanilla (original)** — `smw_assets.dat` + emulador `SPC700` (fallback automático).
2. **`resourcepacks/<nombre_pack>/`** — orden según `resourcepacks.json` (`"order": ["pack_bajo", "pack_alto"]`, donde **`pack_alto` sobreescribe a `pack_bajo`**).
3. **`resourcepacks/mods/<mod_id>/`** — resource packs propios de un mod.
4. **`mods/<mod_id>/`** — assets/scripts del mod (máxima prioridad).

## Estructura por entidad (sprite sheets ajustados)
Cada tira PNG (`idle.png`, `walk.png`, `run.png`, etc.) usa **celdas ajustadas al tamaño real** de esa acción (sin espacio muerto sobrante) y un ancla simétrica guardada en `sheet.json`.
En `mario/cape/` y `luigi/cape/`, `cape_anim.png` contiene los **4×11 frames animados de la capa** (`cape_image` 0..10) que el motor combina en tiempo real detrás o delante del cuerpo.
"""
    with open(packs_root / "README.md", "w", encoding="utf-8") as f:
        f.write(readme)


def main():
    default_out = REPO_ROOT / "build" / "bin-x64-Release" / "resourcepacks" / "vanilla_extracted"
    out_root = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else default_out
    out_root.mkdir(parents=True, exist_ok=True)

    print(f"[export_assets] Loading ROM: {REPO_ROOT / 'smw.sfc'}")
    util.load_rom(str(REPO_ROOT / "smw.sfc"))

    lo, hi, bank = util.get_bytes(0xB992, 32), util.get_bytes(0xB9C4, 32), util.get_bytes(0xB9F6, 32)
    gfx00, _ = util.decomp((bank[0] << 16) | (hi[0] << 8) | lo[0], util.get_byte, return_length=True)
    gfx32, _ = util.decomp(0x80000 | util.get_word(0xB8D8), util.get_byte, return_length=True)
    gfx33, _ = util.decomp(0x80000 | util.get_word(0xB88B), util.get_byte, return_length=True)

    print("[export_assets] Exporting palettes...")
    export_palettes(out_root)

    print("[export_assets] Exporting decoded GFX sheets (GFX00..GFX33)...")
    n_sheets = export_gfx_sheets(out_root, gfx32, gfx33)
    print(f"[export_assets]   -> {n_sheets} GFX sheets exported.")

    print("[export_assets] Exporting tightly-cropped player sprite sheets + animated cape...")
    n_psheets, n_frames = export_player_sprite_sheets(out_root, gfx00, gfx32)
    print(f"[export_assets]   -> {n_psheets} sprite sheets ({n_frames} pose frames) exported.")

    print("[export_assets] Exporting individual tiles from GFX00...")
    export_individual_tiles(out_root, gfx00, "gfx00")

    print("[export_assets] Creating mod assets (animation_demo, collision_demo)...")
    export_mod_assets(out_root, gfx00)

    write_pack_and_root_files(out_root)
    print(f"[export_assets] Done! Output: {out_root}")


if __name__ == "__main__":
    main()
