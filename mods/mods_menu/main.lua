-- ============================================================================
-- Mod: Menu de Mods en la Pantalla de Titulo
-- Permite listar todos los mods de la carpeta mods/, activarlos y desactivarlos
-- guardando los cambios en el JSON central del modloader (mods/mods_config.json).
-- Controles en la pantalla de titulo:
--   [SELECT] o clic en "[MODS]" -> abrir el menu
-- Controles dentro del menu:
--   ARRIBA / ABAJO  -> seleccionar mod
--   A / B / START   -> activar / desactivar mod (o clic en la fila)
--   L / R           -> guardar y recargar mods ahora
--   SELECT          -> cerrar menu
-- ============================================================================

local menu_open = false
local mods = {}
local selected = 1
local prev_inputs = 0
local dirty = false
local status_msg = ""

local BTN = smw.buttons
local GM = smw.game_mode

local function is_on_title()
    local m = smw.get_game_mode()
    return m == GM.title_screen or m == GM.title_demo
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
        status_msg = "ON: " .. m.id
    else
        smw.audio.play_sfx("menu_back")
        status_msg = "OFF: " .. m.id
    end
end

local function open_menu()
    refresh_mods()
    menu_open = true
    dirty = false
    status_msg = "SELECT: CERRAR   R: RECARGAR"
    smw.audio.play_sfx("pause")
    smw.scene.start("mods_menu")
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

-- Overlay en la pantalla de titulo (boton visual "[SELECT] MODS")
smw.on("overlay_render", function(w, h)
    if menu_open or not is_on_title() then
        return
    end
    local bx, by, bw, bh = w - 98, h - 22, 92, 16
    smw.scene.rect(bx, by, bw, bh, 12, 18, 36, 210)
    smw.scene.rect(bx, by, bw, 1, 255, 220, 80, 255)
    smw.scene.rect(bx, by + bh - 1, bw, 1, 255, 220, 80, 255)
    smw.scene.text("[SELECT] MODS", bx + 7, by + 5, 255, 240, 140, 1)
end)

-- Abrir el menu con SELECT desde la pantalla de titulo
smw.on("frame_update", function()
    if menu_open then return end
    if is_on_title() then
        local inp = smw.input.get()
        if (inp.press1 & BTN.select) ~= 0 then
            prev_inputs = inp.hold1
            open_menu()
        end
    end
end)

-- Soporte de clic con el mouse (tanto para abrir como para alternar mods)
smw.on("mouse_down", function(x, y, button)
    if button ~= 1 then return end
    if not menu_open then
        if is_on_title() and x >= 158 and x <= 250 and y >= 202 and y <= 218 then
            open_menu()
        end
        return
    end

    -- Clic en filas de mods
    local start_y = 38
    local row_h = 18
    for i = 1, #mods do
        local ry = start_y + (i - 1) * row_h
        if y >= ry and y < ry + row_h and x >= 10 and x <= 246 then
            selected = i
            toggle_selected()
            return
        end
    end

    -- Clic en barra inferior (RECARGAR / CERRAR)
    if y >= 198 and y <= 218 then
        if x >= 12 and x <= 122 then
            close_menu(true)
        elseif x >= 134 and x <= 244 then
            close_menu(dirty)
        end
    end
end)

-- Logica de navegacion dentro de la escena del menu
smw.on("scene_update", function(inputs)
    if not menu_open then return end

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
    elseif pressed(inputs, BTN.select) then
        close_menu(false)
    end

    prev_inputs = inputs
end)

-- Renderizado del menu de mods (256x224 coords logicas)
smw.on("scene_render", function(w, h)
    if not menu_open then return end

    smw.scene.gradient(10, 14, 34, 24, 34, 68)

    -- Encabezado
    smw.scene.rect(0, 0, w, 26, 18, 24, 52, 255)
    smw.scene.rect(0, 26, w, 2, 255, 210, 70, 255)
    smw.scene.text("MOD MANAGER", 12, 9, 255, 230, 110, 1)
    smw.scene.text(string.format("%d MODS", #mods), w - 52, 9, 170, 200, 255, 1)

    -- Lista de mods
    local start_y = 38
    local row_h = 18
    for i = 1, #mods do
        local m = mods[i]
        local ry = start_y + (i - 1) * row_h
        if ry + row_h > h - 38 then break end

        local is_sel = (i == selected)
        if is_sel then
            smw.scene.rect(8, ry, w - 16, row_h - 2, 54, 78, 138, 255)
            smw.scene.rect(8, ry, 3, row_h - 2, 255, 220, 80, 255)
        else
            smw.scene.rect(8, ry, w - 16, row_h - 2, 20, 28, 56, 200)
        end

        local badge = m.enabled and "[ON]" or "[OFF]"
        local br, bg, bb = 110, 240, 140
        if not m.enabled then br, bg, bb = 240, 110, 110 end

        local label = m.id
        if #label > 22 then label = string.sub(label, 1, 22) end
        smw.scene.text(label, 16, ry + 5, 240, 245, 255, 1)
        smw.scene.text(badge, w - 46, ry + 5, br, bg, bb, 1)
    end

    if #mods == 0 then
        smw.scene.text("NO MODS FOUND", 78, 100, 200, 200, 220, 1)
    end

    -- Detalle del mod seleccionado
    local cur = mods[selected]
    if cur then
        smw.scene.rect(8, h - 42, w - 16, 14, 14, 20, 42, 230)
        local info = string.format("V%s  PRIO:%d", cur.version or "1.0", cur.priority or 0)
        smw.scene.text(info, 14, h - 38, 185, 205, 245, 1)
        smw.scene.text(status_msg, w - 120, h - 38, 255, 230, 140, 1)
    end

    -- Botones inferiores
    smw.scene.rect(12, h - 24, 110, 16, 40, 100, 62, 255)
    smw.scene.text("[R] RECARGAR", 26, h - 19, 220, 255, 225, 1)
    smw.scene.rect(134, h - 24, 110, 16, 70, 56, 98, 255)
    smw.scene.text("[SEL] VOLVER", 150, h - 19, 240, 230, 255, 1)
end)
