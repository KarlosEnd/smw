-- ============================================================================
-- Mod: Submenu de Mods integrado directamente en File Select
-- NO usa una escena separada: mantiene el fondo, la musica, el color math y
-- los controles exactos del menu principal de Super Mario World.
-- Cuando entras a "MODS", se oculta la Capa 3 del menu principal (sus letras)
-- y se dibuja el submenu con los mismos tiles 8x8 blancos y flecha 0x2E.
--
-- Controles (identicos a File Select):
--   ARRIBA / ABAJO  -> mover cursor entre mods, SAVE y CANCEL
--   A / B / START   -> alternar mod ON/OFF, o ejecutar SAVE / CANCEL
--   SELECT / X / Y  -> CANCEL (descartar cambios y volver)
-- ============================================================================

local CURSOR_TILE = 0x2E -- Flecha amarilla original de SMW
local COLOR_WHITE = 0xF8F8F8
local COLOR_YELLOW = 0xF8D830

local submenu_open = false
local mods = {}
local draft = {}
local selected = 1
local cursor_frame = 0

local GM = smw.game_mode

local function is_on_file_select()
    return smw.get_game_mode() == GM.file_select
end

local function total_items()
    return #mods + 2 -- mods + SAVE + CANCEL
end

local function refresh_mods()
    mods = smw.mods.list()
    draft = {}
    for i = 1, #mods do
        draft[i] = mods[i].enabled
    end
    selected = 1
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

-- Hook nativo desde GameMode08_FileSelect al elegir la 5a opcion ("MODS")
smw.on("mods_menu_open", function()
    open_submenu()
end)

-- Actualizacion nativa dentro de GameMode08_FileSelect (usa io.controller_press1 igual que SMW)
smw.on("mods_menu_update", function()
    if not submenu_open then return end
    cursor_frame = cursor_frame + 1

    local inp = smw.input.get()
    local p1 = inp.press1
    local p2 = inp.press2

    -- Mismas mascaras de botones que HandleMenuCursor_Main_ReturnsTwice en smw_00.cpp
    local confirm = ((p1 & 0x90) ~= 0) or ((p2 & 0x80) ~= 0) -- A / B / START
    local back    = ((p1 & 0x40) ~= 0) or ((p2 & 0x40) ~= 0) -- X / Y
    local up      = (p1 & 0x08) ~= 0
    local down    = (p1 & 0x04) ~= 0
    local sel     = (p1 & 0x20) ~= 0

    local count = total_items()
    if confirm then
        if selected <= #mods then
            draft[selected] = not draft[selected]
            cursor_frame = 0
            smw.audio.play_sfx(3, 0x01)
        elseif selected == #mods + 1 then
            close_submenu(true) -- SAVE
        else
            close_submenu(false) -- CANCEL
        end
    elseif back then
        close_submenu(false) -- CANCEL
    elseif up then
        selected = selected - 1
        if selected < 1 then selected = count end
        cursor_frame = 0
        smw.audio.play_sfx(3, 0x06)
    elseif down or sel then
        selected = selected + 1
        if selected > count then selected = 1 end
        cursor_frame = 0
        smw.audio.play_sfx(3, 0x06)
    end
end)

-- Renderizado nativo sobre el fondo original de File Select
smw.on("overlay_render", function(w, h)
    if not is_on_file_select() then
        return
    end

    if not submenu_open then
        -- 5a opcion integrada en el menu principal
        smw.scene.smw_text("MODS", 80, 184, 6, 1, COLOR_WHITE)
        if smw.menu.get_cursor() == 4 then
            local frame = smw.menu.get_cursor_frame()
            if ((frame ~ 0x1F) & 0x18) ~= 0 then
                smw.scene.smw_tile(CURSOR_TILE, 64, 184, 7, false, false, 1)
            end
        end
        return
    end

    -- Submenu de MODS: el fondo original de File Select ya esta debajo
    -- y la Capa 3 del menu principal esta oculta.
    local blink_on = (((cursor_frame ~ 0x1F) & 0x18) ~= 0)

    smw.scene.smw_text("MODS", 112, 48, 6, 1, COLOR_WHITE)

    local start_y = 80
    local row_h = 16
    local n = #mods
    for i = 1, n do
        local m = mods[i]
        local ry = start_y + (i - 1) * row_h

        if i == selected and blink_on then
            smw.scene.smw_tile(CURSOR_TILE, 40, ry, 7, false, false, 1)
        end

        local label = string.upper(m.id)
        if #label > 14 then label = string.sub(label, 1, 14) end
        label = string.gsub(label, "_", " ")
        smw.scene.smw_text(label, 56, ry, 6, 1, COLOR_WHITE)

        local status = draft[i] and "ON" or "OFF"
        local col = draft[i] and COLOR_WHITE or COLOR_YELLOW
        smw.scene.smw_text(status, 184, ry, 6, 1, col)
    end

    local save_y = start_y + n * row_h + 12
    local cancel_y = save_y + row_h

    if selected == n + 1 and blink_on then
        smw.scene.smw_tile(CURSOR_TILE, 40, save_y, 7, false, false, 1)
    end
    smw.scene.smw_text("SAVE", 56, save_y, 6, 1, COLOR_WHITE)

    if selected == n + 2 and blink_on then
        smw.scene.smw_tile(CURSOR_TILE, 40, cancel_y, 7, false, false, 1)
    end
    smw.scene.smw_text("CANCEL", 56, cancel_y, 6, 1, COLOR_WHITE)
end)
