-- ============================================================================
-- Mod: Submenu de Mods integrado directamente en File Select
-- Usa el mismo fondo, logo de SUPER MARIO WORLD, musica, tiles 8x8 con contorno
-- grueso y flecha amarilla 0x2E del menu original.
--
-- Incluye scroll vertical automatico para soportar listas grandes de mods:
--   - Se muestran hasta 4 mods a la vez justo debajo del logo (y = 120..168).
--   - Flechas de scroll arriba/abajo cuando hay mas de 4 mods.
--   - Barra inferior fija con SAVE y CANCEL (y = 192).
--   - Colores: ON = amarillo (0xF8D830), OFF = blanco (0xF8F8F8).
--
-- Controles (identicos a File Select):
--   ARRIBA / ABAJO    -> mover cursor (con scroll automatico)
--   IZQUIERDA/DERECHA -> cambiar entre SAVE y CANCEL cuando estas abajo
--   A / B / START     -> alternar mod ON/OFF, o ejecutar SAVE / CANCEL
--   SELECT / X / Y    -> CANCEL (descartar cambios y volver)
-- ============================================================================

local CURSOR_TILE  = 0x2E     -- Flecha amarilla original de SMW
local COLOR_WHITE  = 0xF8F8F8 -- Texto normal y OFF
local COLOR_YELLOW = 0xF8D830 -- ON y acentos

local VISIBLE_ROWS = 4        -- Maximo de mods visibles a la vez (y=120..168)
local LIST_X       = 56       -- Columna de texto (misma alineacion que MARIO A)
local CURSOR_X     = 40       -- Columna del cursor
local LIST_Y       = 120      -- Empieza justo donde empieza MARIO A
local ROW_H        = 16       -- Espaciado exacto de 16px de SMW
local STATUS_X     = 192      -- Columna de ON / OFF
local ACTIONS_Y    = 192      -- Fila fija de SAVE / CANCEL

local submenu_open = false
local mods = {}
local draft = {}
local selected = 1     -- 1..#mods = mod, #mods+1 = SAVE, #mods+2 = CANCEL
local scroll_top = 1   -- Primer mod visible en la ventana
local cursor_frame = 0

local GM = smw.game_mode

local function is_on_file_select()
    return smw.get_game_mode() == GM.file_select
end

local function total_items()
    return #mods + 2 -- mods + SAVE + CANCEL
end

local function ensure_scroll_visible()
    local n = #mods
    if n <= VISIBLE_ROWS then
        scroll_top = 1
        return
    end
    if selected <= n then
        if selected < scroll_top then
            scroll_top = selected
        elseif selected >= scroll_top + VISIBLE_ROWS then
            scroll_top = selected - VISIBLE_ROWS + 1
        end
    end
end

local function refresh_mods()
    mods = smw.mods.list()
    draft = {}
    for i = 1, #mods do
        draft[i] = mods[i].enabled
    end
    selected = 1
    scroll_top = 1
    cursor_frame = 0
end

local function open_submenu()
    refresh_mods()
    submenu_open = true
    smw.menu.set_submenu_active(true)
end

local function close_submenu(save_changes)
    local changed = false
    if save_changes then
        for i = 1, #mods do
            if draft[i] ~= mods[i].enabled then
                smw.mods.set_enabled(mods[i].id, draft[i])
                changed = true
            end
        end
    end
    submenu_open = false
    smw.menu.set_submenu_active(false)
    smw.audio.play_sfx(3, 0x01)
    if changed then
        smw.log("[mods_menu] Cambios guardados en mods_config.json. Recargando mods...")
        smw.mods.reload()
    end
end

-- Dibuja un triangulo pequeno de indicador de scroll (arriba o abajo)
local function draw_scroll_arrow(cx, cy, is_up)
    if is_up then
        smw.scene.rect(cx - 1, cy,     3, 1, 0, 0, 0, 255)
        smw.scene.rect(cx - 2, cy + 1, 5, 1, 0, 0, 0, 255)
        smw.scene.rect(cx - 3, cy + 2, 7, 2, 0, 0, 0, 255)
        smw.scene.rect(cx,     cy + 1, 1, 1, 248, 216, 48, 255)
        smw.scene.rect(cx - 1, cy + 2, 3, 1, 248, 216, 48, 255)
    else
        smw.scene.rect(cx - 3, cy,     7, 2, 0, 0, 0, 255)
        smw.scene.rect(cx - 2, cy + 2, 5, 1, 0, 0, 0, 255)
        smw.scene.rect(cx - 1, cy + 3, 3, 1, 0, 0, 0, 255)
        smw.scene.rect(cx - 1, cy + 1, 3, 1, 248, 216, 48, 255)
        smw.scene.rect(cx,     cy + 2, 1, 1, 248, 216, 48, 255)
    end
end

-- Hook nativo desde GameMode08_FileSelect al elegir la 5a opcion ("MODS")
smw.on("mods_menu_open", function()
    open_submenu()
end)

-- Controles identicos a File Select
smw.on("mods_menu_update", function()
    if not submenu_open then return end
    cursor_frame = cursor_frame + 1

    local inp = smw.input.get()
    local p1 = inp.press1
    local p2 = inp.press2

    local confirm = ((p1 & 0x90) ~= 0) or ((p2 & 0x80) ~= 0) -- A / B / START
    local back    = ((p1 & 0x40) ~= 0) or ((p2 & 0x40) ~= 0) -- X / Y
    local up      = (p1 & 0x08) ~= 0
    local down    = (p1 & 0x04) ~= 0
    local left    = (p1 & 0x02) ~= 0
    local right   = (p1 & 0x01) ~= 0
    local sel     = (p1 & 0x20) ~= 0

    local n = #mods
    local count = total_items()
    if confirm then
        if selected <= n then
            draft[selected] = not draft[selected]
            cursor_frame = 0
            smw.audio.play_sfx(3, 0x01)
        elseif selected == n + 1 then
            close_submenu(true) -- SAVE
        else
            close_submenu(false) -- CANCEL
        end
    elseif back then
        close_submenu(false) -- CANCEL
    elseif up then
        selected = selected - 1
        if selected < 1 then selected = count end
        ensure_scroll_visible()
        cursor_frame = 0
        smw.audio.play_sfx(3, 0x06)
    elseif down or sel then
        selected = selected + 1
        if selected > count then selected = 1 end
        ensure_scroll_visible()
        cursor_frame = 0
        smw.audio.play_sfx(3, 0x06)
    elseif (left or right) and selected > n then
        -- Permite alternar horizontalmente entre SAVE y CANCEL
        selected = (selected == n + 1) and (n + 2) or (n + 1)
        cursor_frame = 0
        smw.audio.play_sfx(3, 0x06)
    end
end)

-- Renderizado nativo debajo del logo de SUPER MARIO WORLD
smw.on("overlay_render", function(w, h)
    if not is_on_file_select() then
        return
    end

    if not submenu_open then
        -- 5a opcion integrada en el menu principal (debajo de ERASE DATA)
        smw.scene.smw_text("MODS", 80, 184, 6, 1, COLOR_WHITE)
        if smw.menu.get_cursor() == 4 then
            local frame = smw.menu.get_cursor_frame()
            if ((frame ~ 0x1F) & 0x18) ~= 0 then
                smw.scene.smw_tile(CURSOR_TILE, 64, 184, 7, false, false, 1)
            end
        end
        return
    end

    local blink_on = (((cursor_frame ~ 0x1F) & 0x18) ~= 0)
    local n = #mods
    local last_visible = math.min(n, scroll_top + VISIBLE_ROWS - 1)

    -- Indicador superior si hay mods arriba fuera de vista
    if scroll_top > 1 then
        draw_scroll_arrow(128, LIST_Y - 8, true)
    end

    -- Ventana de mods visibles (nunca se sale de la pantalla)
    for i = scroll_top, last_visible do
        local m = mods[i]
        local row_idx = i - scroll_top
        local ry = LIST_Y + row_idx * ROW_H

        if i == selected and blink_on then
            smw.scene.smw_tile(CURSOR_TILE, CURSOR_X, ry, 7, false, false, 1)
        end

        local label = string.upper(m.id)
        if #label > 15 then label = string.sub(label, 1, 15) end
        label = string.gsub(label, "_", " ")
        smw.scene.smw_text(label, LIST_X, ry, 6, 1, COLOR_WHITE)

        -- ON = amarillo, OFF = blanco
        local status = draft[i] and "ON" or "OFF"
        local col = draft[i] and COLOR_YELLOW or COLOR_WHITE
        smw.scene.smw_text(status, STATUS_X, ry, 6, 1, col)
    end

    if n == 0 then
        smw.scene.smw_text("NO MODS", 100, LIST_Y + 16, 6, 1, COLOR_WHITE)
    end

    -- Indicador inferior si hay mas mods abajo fuera de vista
    if last_visible < n then
        draw_scroll_arrow(128, LIST_Y + VISIBLE_ROWS * ROW_H - 4, false)
    end

    -- Barra fija inferior: SAVE y CANCEL
    if selected == n + 1 and blink_on then
        smw.scene.smw_tile(CURSOR_TILE, 56, ACTIONS_Y, 7, false, false, 1)
    end
    smw.scene.smw_text("SAVE", 72, ACTIONS_Y, 6, 1, COLOR_WHITE)

    if selected == n + 2 and blink_on then
        smw.scene.smw_tile(CURSOR_TILE, 136, ACTIONS_Y, 7, false, false, 1)
    end
    smw.scene.smw_text("CANCEL", 152, ACTIONS_Y, 6, 1, COLOR_WHITE)
end)
