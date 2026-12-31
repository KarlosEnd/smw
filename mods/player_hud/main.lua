-- ============================================================================
-- Mod final: HUD de estado del jugador
-- Muestra en pantalla, en cada frame:
--   current_power_up, current_state, x, y, xspeed, yspeed, facing,
--   lives, coins, is_on_yoshi
-- (vía smw.player.get() + smw.ui.text, renderizado en overlay_render).
-- ============================================================================

local hud_id = nil

smw.on("frame_update", function()
    local p = smw.player.get()
    local s = string.format(
        "PWR:%d STATE:%d X:%d Y:%d XVS:%d YVS:%d FAC:%d LIVES:%d COINS:%d YOSHI:%d",
        p.power_up,    -- current_power_up (legado 0x19)
        p.state,       -- current_state    (legado 0x71)
        p.xpos,        -- x                (legado 0x94/0xD1)
        p.ypos,        -- y                (legado 0x96/0xD3)
        p.xspeed,      -- xspeed           (legado 0x7B)
        p.yspeed,      -- yspeed           (legado 0x7D)
        p.facing,      -- facing           (legado 0x76)
        p.lives,       -- lives            (legado 0xDBE)
        p.coins,       -- coins            (legado 0xDBF)
        p.riding_yoshi and 1 or 0  -- is_on_yoshi  (legado 0x187A)
    )
    if hud_id == nil then
        hud_id = smw.ui.text(0, s, 4, 4, 255, 255, 255)
    else
        smw.ui.text(hud_id, s, 4, 4, 255, 255, 255)
    end
end)

smw.log("[player_hud] HUD de jugador activo: PWR STATE X Y XVS YVS FAC LIVES COINS YOSHI")
