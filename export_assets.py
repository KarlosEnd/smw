"""
SMW Assembled Asset Exporter
============================
Exports ready-to-edit modern assets directly from smw.sfc + exact assembly
tables parsed from src/smw_00.cpp into a layered resource pack folder:

  <out_dir>/
    pack.json
    sprites/player/{small,big,fire,cape}/*.png  (+ poses.json)
    sprites/player/luigi/{small,big,fire,cape}/*.png
    sprites/enemies/                            (ready for sprite_XX.png)
    gfx_sheets/gfx00.png .. gfx33.png           (+ gfx_sheets.json)
    palettes/palettes.json

Usage:
  python export_assets.py [out_dir]
"""

import json
import os
import re
import sys
from pathlib import Path

import numpy as np
from PIL import Image

REPO_ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(REPO_ROOT / "assets"))
import util  # noqa: E402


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
    """Decode one 8x8 SNES 4bpp planar tile (32 bytes) -> (8, 8) uint8 indices 0..15."""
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
    """Decode one 8x8 SNES 3bpp planar tile (24 bytes) -> (8, 8) uint8 indices 0..7."""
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


def decode_tile_2bpp(data, offset):
    """Decode one 8x8 SNES 2bpp planar tile (16 bytes) -> (8, 8) uint8 indices 0..3."""
    tile = np.zeros((8, 8), dtype=np.uint8)
    if offset < 0 or offset + 16 > len(data):
        return tile
    for y in range(8):
        p0 = data[offset + y * 2]
        p1 = data[offset + y * 2 + 1]
        for x in range(8):
            bit = 7 - x
            tile[y, x] = ((p0 >> bit) & 1) | (((p1 >> bit) & 1) << 1)
    return tile


def render_sheet_png(data, bpp, palette_rgba, tiles_per_row=16):
    """Decode an entire planar GFX buffer into an RGBA sheet PNG."""
    bytes_per_tile = {2: 16, 3: 24, 4: 32}[bpp]
    num_tiles = len(data) // bytes_per_tile
    if num_tiles == 0:
        return None, 0
    rows = (num_tiles + tiles_per_row - 1) // tiles_per_row
    img = np.zeros((rows * 8, tiles_per_row * 8, 4), dtype=np.uint8)
    decoder = {2: decode_tile_2bpp, 3: decode_tile_3bpp, 4: decode_tile_4bpp}[bpp]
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
    """Build 16-entry RGBA palette for Mario/Luigi (CGRAM 0x80..0x8F).
    Verified directly against BufferPalettesRoutines_Levels() in src/smw_00.cpp:
      - 0x80: transparent
      - 0x81: 0x7FFF (white) from LoadColorInVerticalStrip(0x102, 0x7FFF)
      - 0x82..0x85: kGlobalPalettes_Objects[24..27] from LoadColors(..., 132, 5, 9)
      - 0x86..0x8F: kPlayerPalettes (10 colors uploaded by UploadPlayerGFX)
    """
    obj = list(util.get_words(0x00B250, 60))
    pal = [(0, 0, 0, 0), (255, 255, 255, 255)]
    for w in obj[24:28]:
        pal.append(snes_bgr555_to_rgba(w))
    for w in words10:
        pal.append(snes_bgr555_to_rgba(w))
    return pal[:16]


def tile_offset_from_ptr_idx(idx):
    # Exact formula from PlayerGFXRt_00F636 in src/smw_00.cpp:
    #   t = (r & 0xf7) << 6 | ((r & 0x8) ? 0x4000 : 0);
    return ((idx & 0xF7) << 6) | (0x4000 if (idx & 0x08) else 0)


def decode_16x16_4bpp(gfx_bytes, base_offset, bottom_offset=None):
    """Decode a 16x16 SMW dynamic sprite tile (top 2x1 tiles + bottom 2x1 tiles)."""
    if bottom_offset is None:
        bottom_offset = base_offset + 0x200
    out = np.zeros((16, 16), dtype=np.uint8)
    out[0:8, 0:8] = decode_tile_4bpp(gfx_bytes, base_offset)
    out[0:8, 8:16] = decode_tile_4bpp(gfx_bytes, base_offset + 32)
    out[8:16, 0:8] = decode_tile_4bpp(gfx_bytes, bottom_offset)
    out[8:16, 8:16] = decode_tile_4bpp(gfx_bytes, bottom_offset + 32)
    return out


def decode_16x16_from_sheet(gfx_bytes, charnum, bpp=4):
    """Decode a 16x16 sprite tile by OAM charnum from a 16-tile-wide sheet."""
    bpt = 32 if bpp == 4 else 24
    dec = decode_tile_4bpp if bpp == 4 else decode_tile_3bpp
    out = np.zeros((16, 16), dtype=np.uint8)
    out[0:8, 0:8] = dec(gfx_bytes, (charnum + 0) * bpt)
    out[0:8, 8:16] = dec(gfx_bytes, (charnum + 1) * bpt)
    out[8:16, 0:8] = dec(gfx_bytes, (charnum + 16) * bpt)
    out[8:16, 8:16] = dec(gfx_bytes, (charnum + 17) * bpt)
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


# Human-readable SMW player pose names (0x00..0x45), verified visually.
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


def assemble_player_pose(
    pose,
    powerup,
    facing_dir,
    cape_image,
    gfx32,
    gfx33,
    palette_rgba,
    tables,
    head_ptrs,
    body_ptrs,
):
    """Assemble one player pose exactly as PlayerGFXRt() in src/smw_00.cpp does."""
    # Fixed canvas covering all SMW player + cape displacements around anchor (24, 16).
    canvas_w, canvas_h = 64, 64
    origin_x, origin_y = 24, 16

    v5 = pose
    r4 = 0xE8 if v5 == 67 else 0xC8  # -24 vs -56
    if v5 == 41 and powerup == 0:
        v5 = 32

    disp_idx_table = tables["xy_disp_idx_idx"]
    xy_disp_idx = tables["xy_disp_idx"]
    x_disp = tables["x_disp"]
    y_disp = tables["y_disp"]
    pow_idx = tables["powerup_tileset_idx"]
    tiles_idx_tbl = tables["tiles_idx"]
    tiles_tbl = tables["tiles"]
    cape_00e18e = tables["cape_e18e"]
    cape_00e1d4 = tables["cape_e1d4"]
    cape_tile_ptr_idx = tables["cape_tile_ptr_idx"]
    cape_e266 = tables["cape_e266"]
    cape_xy_disp_idx = tables["cape_xy_disp_idx"]

    r5 = xy_disp_idx[(facing_dir | disp_idx_table[v5]) % len(xy_disp_idx)]
    v13 = pose
    if pose < 0x3D:
        v13 = pow_idx[powerup] + pose
    v13 = min(v13, len(tiles_idx_tbl) - 1)

    r6 = tiles_idx_tbl[v13]
    r10 = head_ptrs[v13]
    r11 = body_ptrs[v13]

    # Build dynamic VRAM slots (head=0x00, body=0x02, cape=0x04, tile7=0x7F)
    head_off = tile_offset_from_ptr_idx(r10)
    body_off = tile_offset_from_ptr_idx(r11)
    slot_head = decode_16x16_4bpp(gfx32, head_off)
    slot_body = decode_16x16_4bpp(gfx32, body_off)

    oam_entries = []  # (charnum, dx, dy, is_big, flip_x, tile_override)
    hide_flags = 0

    def push_slot(is_big, disp_pos, tile_tbl_idx, force_flip=False, hide_check=False):
        nonlocal hide_flags
        if hide_check:
            skip = (hide_flags & 1) != 0
            hide_flags >>= 1
            if skip:
                return
        if tile_tbl_idx >= len(tiles_tbl):
            return
        ch = tiles_tbl[tile_tbl_idx]
        if ch >= 0x80:
            return
        idx = disp_pos >> 1
        if idx >= len(x_disp) or idx >= len(y_disp):
            return
        dx = signed16(x_disp[idx])
        dy = signed16(y_disp[idx])
        # In SMW: facing_direction 0=left (no X-flip), 1=right (X-flip = 0x40).
        fx = (facing_dir != 0) ^ force_flip
        oam_entries.append((ch, dx, dy, bool(is_big), fx))

    # 4 player OAM slots (bits 7..4 of r4 control 16x16 vs 8x8)
    for i in range(4):
        is_big = (r4 & (0x80 >> i)) != 0
        # Special case from smw_00.cpp line 5094:
        # if (r4 == 0xE8) oam[66].flags ^= 0x40;
        force_flip = (r4 == 0xE8 and i == 2)
        push_slot(is_big, r5 + i * 2, r6 + i, force_flip=force_flip)

    # Optional cape overlay for Cape Mario (powerup == 2)
    slot_cape = None
    slot_tile7 = None
    if powerup == 2 and pose < len(cape_00e18e):
        v22 = cape_00e18e[pose]
        if v22 + 4 < len(cape_00e1d4):
            hide_flags = cape_00e1d4[v22]
            r12 = cape_00e1d4[v22 + 1]
            r13 = cape_00e1d4[v22 + 3]
            r14 = cape_00e1d4[v22 + 4]
            if r12 >= 4:
                v24 = cape_00e1d4[v22 + 2]
            else:
                v23 = r12 | (4 * cape_image)
                if v23 < len(cape_tile_ptr_idx):
                    r12 = cape_tile_ptr_idx[v23]
                    v24 = cape_e266[v23]
                else:
                    v24 = 0
            cr5 = cape_xy_disp_idx[(facing_dir | v24) % len(cape_xy_disp_idx)]
            slot_cape = decode_16x16_4bpp(gfx32, 32 * r12)
            slot_tile7 = decode_tile_4bpp(gfx32, 32 * r13)

            cr4 = r4
            cr6 = 44
            if (hide_flags & 0x80) == 0:
                is_big = (cr4 & 0x08) != 0
                push_slot(is_big, cr5, cr6, hide_check=True)
                cr5 += 2
                cr6 += 1
                cr4 = (cr4 << 1) & 0xFF
            push_slot((cr4 & 0x08) != 0, cr5, cr6, hide_check=True)
            push_slot((cr4 & 0x04) != 0, cr5 + 2, r14, hide_check=True)

    # Render in reverse OAM order (lower OAM index on top — cape behind/front matches game)
    canvas = np.zeros((canvas_h, canvas_w, 4), dtype=np.uint8)
    for ch, dx, dy, is_big, fx in reversed(oam_entries):
        if ch == 0x00:
            tile = slot_head if is_big else slot_head[0:8, 0:8]
        elif ch == 0x02:
            tile = slot_body if is_big else slot_body[0:8, 0:8]
        elif ch == 0x04 and slot_cape is not None:
            tile = slot_cape if is_big else slot_cape[0:8, 0:8]
        elif ch == 0x7F and slot_tile7 is not None:
            tile = slot_tile7
        elif is_big:
            # Extra tiles (spin/yoshi/net/cape flaps) come from GFX33 or SP1/GFX00.
            # Prefer GFX32/GFX33 depending on charnum range.
            tile = decode_16x16_from_sheet(gfx32, ch, bpp=4)
            if not np.any(tile):
                tile = decode_16x16_from_sheet(gfx33, ch, bpp=4)
        else:
            tile = decode_tile_4bpp(gfx32, ch * 32)
            if not np.any(tile):
                tile = decode_tile_4bpp(gfx33, ch * 32)
        blit_indexed_tile(canvas, tile, origin_x + dx, origin_y + dy, palette_rgba, flip_x=fx)

    return Image.fromarray(canvas, "RGBA"), len(oam_entries)


def crop_to_content_with_meta(img, origin_x=24, origin_y=16, pad=0):
    arr = np.array(img)
    alpha = arr[:, :, 3]
    ys, xs = np.where(alpha > 0)
    if len(xs) == 0:
        return None
    x0 = max(0, int(xs.min()) - pad)
    y0 = max(0, int(ys.min()) - pad)
    x1 = min(arr.shape[1], int(xs.max()) + 1 + pad)
    y1 = min(arr.shape[0], int(ys.max()) + 1 + pad)
    return img.crop((x0, y0, x1, y1)), {
        "width": int(x1 - x0),
        "height": int(y1 - y0),
        "anchor_x": int(origin_x - x0),
        "anchor_y": int(origin_y - y0),
    }


def export_palettes(out_root):
    pal_dir = out_root / "palettes"
    pal_dir.mkdir(parents=True, exist_ok=True)

    def read_pal(addr, count):
        words = list(util.get_words(addr, count))
        return [snes_bgr555_to_hex(w) for w in words]

    player_words = list(util.get_words(0x00B2C8, 40))
    data = {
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

    # GFX00..GFX31 from ROM pointer table at 0xB992 / 0xB9C4 / 0xB9F6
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

    # GFX32 (player tiles, 4bpp) and GFX33 (animation tiles, 4bpp)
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


def export_player_sprites(out_root, gfx32, gfx33):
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
        ("mario", "", {
            0: ("small", build_player_palette_rgba(player_words[0:10])),
            1: ("big", build_player_palette_rgba(player_words[0:10])),
            2: ("cape", build_player_palette_rgba(player_words[0:10])),
            3: ("fire", build_player_palette_rgba(player_words[20:30])),
        }),
        ("luigi", "luigi", {
            0: ("small", build_player_palette_rgba(player_words[10:20])),
            1: ("big", build_player_palette_rgba(player_words[10:20])),
            2: ("cape", build_player_palette_rgba(player_words[10:20])),
            3: ("fire", build_player_palette_rgba(player_words[20:30])),
        }),
    ]

    total_pngs = 0
    manifest = []

    for char_name, subdir, forms in characters:
        for powerup, (form_name, pal) in forms.items():
            out_dir = out_root / "sprites" / "player"
            if subdir:
                out_dir = out_dir / subdir
            out_dir = out_dir / form_name
            out_dir.mkdir(parents=True, exist_ok=True)

            # Use a consistent 48x48 canvas anchored at (16, 8) so animations line up cleanly
            # when artists open them side-by-side or load them as sprite sheets!
            # Also save cropped metadata in poses.json.
            for pose in range(0x46):
                img, n_oam = assemble_player_pose(
                    pose=pose,
                    powerup=powerup,
                    facing_dir=1,  # Facing right
                    cape_image=0,
                    gfx32=gfx32,
                    gfx33=gfx33,
                    palette_rgba=pal,
                    tables=tables,
                    head_ptrs=head_ptrs,
                    body_ptrs=body_ptrs,
                )
                if n_oam == 0:
                    continue
                cropped = crop_to_content_with_meta(img, origin_x=24, origin_y=16, pad=1)
                if cropped is None:
                    continue
                cimg, meta = cropped
                slug = POSE_NAMES.get(pose, f"pose_{pose:02x}")
                fname = f"{pose:02x}_{slug}.png"
                cimg.save(out_dir / fname)
                rel = (out_dir / fname).relative_to(out_root).as_posix()
                manifest.append({
                    "character": char_name,
                    "powerup": form_name,
                    "pose_hex": f"0x{pose:02X}",
                    "name": slug,
                    "file": rel,
                    "oam_pieces": n_oam,
                    **meta,
                })
                total_pngs += 1

    # Ensure sprites/enemies folder exists as a clean drop-in target
    (out_root / "sprites" / "enemies").mkdir(parents=True, exist_ok=True)

    with open(out_root / "sprites" / "player" / "poses.json", "w", encoding="utf-8") as f:
        json.dump({"count": len(manifest), "poses": manifest}, f, indent=2)
    return total_pngs


def write_pack_and_root_files(out_root):
    # pack.json for vanilla_extracted (disabled by default so SPC/ROM remain active until edited/copied)
    pack_json = {
        "id": "vanilla_extracted",
        "name": "Vanilla Extracted (Referencia)",
        "version": "1.0.0",
        "author": "SMW Asset Exporter",
        "description": "Assets ensamblados extraidos del juego original para usar como plantilla. Desactivado por defecto para mantener musica infinita SPC700.",
        "priority": -100,
        "enabled": False,
    }
    with open(out_root / "pack.json", "w", encoding="utf-8") as f:
        json.dump(pack_json, f, indent=2, ensure_ascii=False)

    packs_root = out_root.parent
    (packs_root / "mods").mkdir(parents=True, exist_ok=True)

    order_path = packs_root / "resourcepacks.json"
    if not order_path.exists():
        order_json = {
            "_comment": "Orden de capas de abajo hacia arriba: los packs que esten mas abajo/al final sobreescriben a los de arriba en los archivos que tengan.",
            "order": []
        }
        with open(order_path, "w", encoding="utf-8") as f:
            json.dump(order_json, f, indent=2, ensure_ascii=False)

    readme = """# Resource Packs (Sistema de Capas)

Esta carpeta vive junto a `mods/` en la carpeta del ejecutable (`smw.exe`).
Los **resource packs** son carpetas organizadas por tipo de recurso y se cargan **en capas**:

## Orden de prioridad (de menor a mayor)
1. **Vanilla (original)** — `smw_assets.dat` + emulador `SPC700` (fallback automático).
2. **`resourcepacks/<nombre_pack>/`** — según el orden en `resourcepacks.json` (`"order": ["base", "hd"]`, donde **`hd` sobreescribe a `base`** en cada archivo que contenga).
3. **`resourcepacks/mods/<mod_id>/`** — resource packs propios de un mod (sobreescriben a los packs base).
4. **`mods/<mod_id>/`** — assets/scripts del mod (máxima prioridad).

## Estructura recomendada de un pack
```text
mi_pack/
  pack.json
  sprites/
    player/
      small/        # 00_idle.png, 01_walk_1.png, ...
      big/
      fire/
      cape/
      luigi/        # variantes de Luigi
    enemies/        # sprite_XX.png (override automático en pantalla)
  gfx_sheets/       # gfx00.png .. gfx33_anim.png
  palettes/
    palettes.json
  audio/
    sfx_ch1/        # 01_hit_head.wav, 04_spin_jump.wav, ...
    sfx_ch2/        # 01_jump.wav, ...
    sfx_ch3/        # 01_coin.wav, 05_1up.wav, ...
    music/          # 01_overworld_athletic.wav, 02_overworld_main.wav, ...
```

## Cómo crear un pack nuevo
1. Copia únicamente los archivos que quieras reemplazar desde `vanilla_extracted/` a una carpeta nueva, por ejemplo `resourcepacks/mi_pack/`, manteniendo la misma estructura de subcarpetas.
2. Agrega un `pack.json` con `"enabled": true`.
3. (Opcional) Lista `"mi_pack"` en `resourcepacks.json` dentro de `"order"` para controlar su posición en la pila de capas.

> `vanilla_extracted/` tiene `"enabled": false` por defecto para servir como referencia/plantilla sin reemplazar la música infinita del chip SPC700 por clips WAV finitos.
"""
    with open(packs_root / "README.md", "w", encoding="utf-8") as f:
        f.write(readme)


def main():
    default_out = REPO_ROOT / "build" / "bin-x64-Release" / "resourcepacks" / "vanilla_extracted"
    out_root = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else default_out
    out_root.mkdir(parents=True, exist_ok=True)

    print(f"[export_assets] Loading ROM: {REPO_ROOT / 'smw.sfc'}")
    util.load_rom(str(REPO_ROOT / "smw.sfc"))

    gfx32, _ = util.decomp(0x80000 | util.get_word(0xB8D8), util.get_byte, return_length=True)
    gfx33, _ = util.decomp(0x80000 | util.get_word(0xB88B), util.get_byte, return_length=True)

    print("[export_assets] Exporting palettes...")
    export_palettes(out_root)

    print("[export_assets] Exporting decoded GFX sheets (GFX00..GFX33)...")
    n_sheets = export_gfx_sheets(out_root, gfx32, gfx33)
    print(f"[export_assets]   -> {n_sheets} GFX sheets exported.")

    print("[export_assets] Exporting assembled player sprites (Mario & Luigi, all powerups & poses)...")
    n_poses = export_player_sprites(out_root, gfx32, gfx33)
    print(f"[export_assets]   -> {n_poses} player pose PNGs exported.")

    write_pack_and_root_files(out_root)
    print(f"[export_assets] Done! Output: {out_root}")


if __name__ == "__main__":
    main()
