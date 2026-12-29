-- ============================================================================
-- Mod: Menu de Mods integrado en el Menu Principal (File Select)
-- Usa los tiles 8x8 originales de Capa 3 de Super Mario World (VRAM + CGRAM)
-- y exactamente los mismos controles del menu principal:
--   ARRIBA / ABAJO -> mover cursor
--   A / B / START  -> entrar / activar o desactivar mod
--   L / R          -> recargar mods desde mods/mods_config.json
--   SELECT / X / Y -> volver al menu principal
-- ============================================================================

local SCENE_NAME = "mods_menu"
local CURSOR_TILE = 0x2E -- Flecha amarilla original del menu de SMW

local menu_open = false
local mods = {}
local selected = 1
local prev_inputs = 0
local dirty = false

local BTN = smw.buttons
local GM = smw.game_mode

local function is_on_file_select()
    return smw.get_game_mode() == GM.file_select
end

local function refresh_mods()
    mods = smw.mods.list()
    if selected < 1 then selected = 1 end
    if selected > #mods then selected = math.max(1, #mods) end
end

local function pressed(inputs, mask)
    return (inputs & mask) ~= 0 and (prev_inputs & mask) == 0
end

local function toggle_selected()
    local m = mods[selected]
    if not m then return end
    local new_state = not m.enabled
    smw.mods.set_enabled(m.id, new_state)
    m.enabled = new_state
    dirty = true
    if new_state then
        smw.audio.play_sfx("menu_confirm")
    else
        smw.audio.play_sfx("menu_back")
    end
end

local function open_menu()
    refresh_mods()
    menu_open = true
    dirty = false
    -- Ignora los botones que ya estaban presionados al abrir el menu.
    prev_inputs = 0x0FFF
    smw.scene.start(SCENE_NAME)
end

local function close_menu(do_reload)
    menu_open = false
    smw.audio.play_sfx("menu_back")
    smw.scene.stop()
    if do_reload then
        smw.log("[mods_menu] Recargando mods desde mods_config.json...")
        smw.mods.reload()
    end
end

-- Hook nativo desde GameMode08_FileSelect cuando se selecciona la 5a opcion ("MODS")
smw.on("mods_menu_open", function()
    open_menu()
end)

-- Dibuja "MODS" y el cursor original 0x2E en File Select (col 8-10, fila 23 -> x=64/80, y=184)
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

-- Navegacion dentro del submenu (usa los mismos controles de SMW)
smw.on("scene_update", function(inputs)
    if not menu_open or smw.scene.get_name() ~= SCENE_NAME then
        return
    end

    if pressed(inputs, BTN.up) then
        if #mods > 0 then
            selected = selected - 1
            if selected < 1 then selected = #mods end
            smw.audio.play_sfx("menu_move")
        end
    elseif pressed(inputs, BTN.down) then
        if #mods > 0 then
            selected = selected + 1
            if selected > #mods then selected = 1 end
            smw.audio.play_sfx("menu_move")
        end
    elseif pressed(inputs, BTN.a) or pressed(inputs, BTN.b) or pressed(inputs, BTN.start) then
        toggle_selected()
    elseif pressed(inputs, BTN.r) or pressed(inputs, BTN.l) then
        close_menu(true)
    elseif pressed(inputs, BTN.select) or pressed(inputs, BTN.y) or pressed(inputs, BTN.x) then
        close_menu(dirty)
    end

    prev_inputs = inputs
end)

-- Renderizado del submenu usando la misma estetica y fuente 8x8 de File Select
smw.on("scene_render", function(w, h)
    if not menu_open or smw.scene.get_name() ~= SCENE_NAME then
        return
    end

    -- Mismo fondo oscuro azulado del File Select / Erase Data
    smw.scene.clear(8, 16, 48)

    -- Marco interior sutil estilo pantalla de SMW
    smw.scene.rect(16, 20, w - 32, h - 40, 0, 0, 0, 210)
    smw.scene.rect(16, 20, w - 32, 2, 248, 216, 56, 255)
    smw.scene.rect(16, h - 22, w - 32, 2, 248, 216, 56, 255)
    smw.scene.rect(16, 20, 2, h - 40, 248, 216, 56, 255)
    smw.scene.rect(w - 18, 20, 2, h - 40, 248, 216, 56, 255)

    -- Titulo centrado con fuente original SMW Capa 3
    smw.scene.smw_text("MODS", 112, 32, 6, 1)

    -- Lista de mods con espaciado de 16px (igual que MARIO A / B / C / ERASE DATA)
    local start_y = 64
    local row_h = 16
    for i = 1, #mods do
        local m = mods[i]
        local ry = start_y + (i - 1) * row_h
        if ry > h - 64 then break end

        if i == selected then
            local frame = smw.get_frame()
            if ((frame ~ 0x1F) & 0x18) ~= 0 then
                smw.scene.smw_tile(CURSOR_TILE, 28, ry, 7, false, false, 1)
            end
        end

        local label = string.upper(m.id)
        if #label > 16 then label = string.sub(label, 1, 16) end
        -- Reemplaza guion bajo por espacio para legibilidad en la fuente SMW
        label = string.gsub(label, "_", " ")
        smw.scene.smw_text(label, 44, ry, 6, 1)

        local status = m.enabled and "ON" or "OFF"
        local pal = m.enabled and 6 or 7
        smw.scene.smw_text(status, w - 52, ry, pal, 1)
    end

    if #mods == 0 then
        smw.scene.smw_text("NO MODS", 100, 96, 6, 1)
    end

    -- Pie con controles usando fuente original SMW
    smw.scene.smw_text("R RELOAD", 28, h - 40, 6, 1)
    smw.scene.smw_text("SEL BACK", w - 92, h - 40, 6, 1)
end)
