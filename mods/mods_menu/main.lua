-- ============================================================================
-- Mod: Menu de Mods integrado en el Menu Principal (File Select)
-- Mismo fondo plano, misma fuente 8x8 de Capa 3 y mismo cursor 0x2E de SMW.
-- Controles:
--   ARRIBA / ABAJO -> mover cursor entre mods, SAVE y CANCEL
--   A / B / START  -> alternar mod ON/OFF, o ejecutar SAVE / CANCEL
--   SELECT / X / Y -> CANCEL (descartar cambios y volver)
-- ============================================================================

local SCENE_NAME = "mods_menu"
local CURSOR_TILE = 0x2E -- Flecha amarilla original de SMW

local menu_open = false
local mods = {}
local draft = {} -- Copia temporal de estados enabled hasta elegir SAVE
local selected = 1
local prev_inputs = 0

local BTN = smw.buttons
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
end

local function pressed(inputs, mask)
    return (inputs & mask) ~= 0 and (prev_inputs & mask) == 0
end

local function open_menu()
    refresh_mods()
    menu_open = true
    prev_inputs = 0x0FFF
    smw.scene.start(SCENE_NAME)
end

local function cancel_menu()
    menu_open = false
    smw.audio.play_sfx(3, 0x01)
    smw.scene.stop()
end

local function save_and_close()
    local changed = false
    for i = 1, #mods do
        if draft[i] ~= mods[i].enabled then
            smw.mods.set_enabled(mods[i].id, draft[i])
            changed = true
        end
    end
    menu_open = false
    smw.audio.play_sfx(3, 0x01)
    smw.scene.stop()
    if changed then
        smw.log("[mods_menu] Cambios guardados en mods_config.json. Recargando mods...")
        smw.mods.reload()
    end
end

local function activate_selected()
    local n = #mods
    if selected <= n then
        draft[selected] = not draft[selected]
        smw.audio.play_sfx(3, 0x06)
    elseif selected == n + 1 then
        save_and_close()
    else
        cancel_menu()
    end
end

-- Hook nativo desde GameMode08_FileSelect al elegir la 5a opcion ("MODS")
smw.on("mods_menu_open", function()
    open_menu()
end)

-- Dibuja "MODS" y el cursor original 0x2E en File Select (misma columna y ritmo de 16px)
smw.on("overlay_render", function(w, h)
    if menu_open or not is_on_file_select() then
        return
    end
    smw.scene.smw_text("MODS", 80, 184, 6, 1)

    if smw.menu.get_cursor() == 4 then
        local frame = smw.menu.get_cursor_frame()
        if ((frame ~ 0x1F) & 0x18) ~= 0 then
            smw.scene.smw_tile(CURSOR_TILE, 64, 184, 7, false, false, 1)
        end
    end
end)

-- Controles identicos a File Select
smw.on("scene_update", function(inputs)
    if not menu_open or smw.scene.get_name() ~= SCENE_NAME then
        return
    end

    local count = total_items()
    if pressed(inputs, BTN.up) then
        selected = selected - 1
        if selected < 1 then selected = count end
        smw.audio.play_sfx(3, 0x06)
    elseif pressed(inputs, BTN.down) then
        selected = selected + 1
        if selected > count then selected = 1 end
        smw.audio.play_sfx(3, 0x06)
    elseif pressed(inputs, BTN.a) or pressed(inputs, BTN.b) or pressed(inputs, BTN.start) then
        activate_selected()
    elseif pressed(inputs, BTN.select) or pressed(inputs, BTN.y) or pressed(inputs, BTN.x) then
        cancel_menu()
    end

    prev_inputs = inputs
end)

-- Renderizado nativo igual al File Select de SMW (mismo fondo, fuente 8x8 y espaciado de 16px)
smw.on("scene_render", function(w, h)
    if not menu_open or smw.scene.get_name() ~= SCENE_NAME then
        return
    end

    -- Exactamente el mismo color de fondo vivo de File Select (CGRAM[0])
    smw.scene.clear_bg()

    local frame = smw.get_frame()
    local blink_on = (((frame ~ 0x1F) & 0x18) ~= 0)

    -- Titulo centrado estilo "SUPER MARIO WORLD" / "ERASE DATA"
    smw.scene.smw_text("MODS", 112, 48, 6, 1)

    -- Lista de mods con alineacion identica (cursor x=40, texto x=56, fila +16px)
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
        smw.scene.smw_text(label, 56, ry, 6, 1)

        local status = draft[i] and "ON" or "OFF"
        local pal = draft[i] and 6 or 7
        smw.scene.smw_text(status, 184, ry, pal, 1)
    end

    -- Opciones SAVE y CANCEL integradas al final de la misma lista
    local save_y = start_y + n * row_h + 12
    local cancel_y = save_y + row_h

    if selected == n + 1 and blink_on then
        smw.scene.smw_tile(CURSOR_TILE, 40, save_y, 7, false, false, 1)
    end
    smw.scene.smw_text("SAVE", 56, save_y, 6, 1)

    if selected == n + 2 and blink_on then
        smw.scene.smw_tile(CURSOR_TILE, 40, cancel_y, 7, false, false, 1)
    end
    smw.scene.smw_text("CANCEL", 56, cancel_y, 6, 1)
end)
