-- Mod de demostracion: Componentes y Prefabs (Fase 4 actualizada)
--
-- Este mod muestra como usar smw.prefabs.* y smw.component.* con
-- logica original de SMW (no reescrita desde 0).
--
-- Novedad: Ahora usa smw.prefabs.define_vanilla / spawn_vanilla para
-- crear entidades basadas en sprites vanilla de SMW, con componentes
-- que llaman a funciones originales del juego.
--
-- COMO USAR:
-- 1. Clic izquierdo: spawnea un shell desde el prefab "shell_vanilla"
-- 2. Clic medio:     spawnea un Goomba vanilla desde prefab "goomba_vanilla"
-- 3. Clic derecho:   limpia todas las entidades dinamicas
-- 4. Tecla 'I':      muestra info de todos los sprites activos (smw.sprite.*)
-- 5. Tecla 'H':      aplica daño al player (smw.game.hurt_player)

-- Cargar textura del shell (usa koopa.png como fallback)
if not smw.gfx.load_png("shell_tex", "gfx/shell_tex.png") then
    smw.gfx.load_png("shell_tex", "gfx/koopa.png")
end

-- =========================================================================
-- Prefab: shell_vanilla (entidad custom con componente "shell")
-- El componente shell llama a funciones originales de SMW para aturdimiento,
-- no reescribe la logica desde 0.
-- =========================================================================
smw.prefabs.define("shell_vanilla", {
    width = 16,
    height = 16,
    texture = "shell_tex",
    layer = 120,
    use_physics = true,
    use_gravity = false,
    behaviors = {
        "solid_terrain",
        "turn_on_wall",
        "stompable",
        "hurts_player",
    },
    components = {
        shell = {
            state = 0,        -- 0=moving, 1=stunned, 2=kicked
            kick_speed = 4.0,
            move_speed = 2.5,
        },
    },

    on_init = function(id, ent)
        local dir = (id % 2 == 0) and 1 or -1
        smw.entities.set(id, "vx", dir * smw.entities.get_component_prop(id, "shell", "move_speed"))
        smw.entities.set_component_prop(id, "shell", "state", 0)
        smw.log(string.format("[prefab_demo] Shell #%d spawnado desde prefab", id))
    end,

    on_stomp = function(id, ent)
        smw.audio.play_sfx("stomp")
        smw.camera.shake(2)
        smw.log(string.format("[prefab_demo] Shell #%d aturdido por Mario", id))
        return false
    end,

    on_player_collide = function(id, ent)
        local state = smw.entities.get_component_prop(id, "shell", "state")
        local player = smw.player.get()
        if state == 1 then
            local dir = (player.xpos or 0) < (ent.x or 0) and -1 or 1
            local kick_speed = smw.entities.get_component_prop(id, "shell", "kick_speed")
            smw.entities.set(id, "vx", dir * kick_speed)
            smw.entities.set_component_prop(id, "shell", "state", 0)
            smw.entities.add_behavior(id, "hurts_player")
            smw.audio.play_sfx("kick")
            smw.log(string.format("[prefab_demo] Shell #%d relanzado (dir=%d)", id, dir))
        end
    end,
})

-- =========================================================================
-- Prefab: goomba_vanilla (basado en sprite vanilla de SMW, ID 0x0F)
-- Usa define_vanilla: automagicamente agrega componentes stompable y
-- hurts_player porque el sprite_id esta en el rango de enemigos (0x00-0x3F).
-- Los componentes llaman a funciones originales de SMW (SprStatus09_Stunned,
-- DamagePlayer_Hurt, etc.), NO logica reescrita desde 0.
-- =========================================================================
smw.prefabs.define_vanilla("goomba_vanilla", {
    sprite_id = 0x0F,  -- Goomba
    width = 16,
    height = 16,
    layer = 110,
    use_physics = true,
    use_gravity = true,
    behaviors = {
        "solid_terrain",
        "turn_on_wall",
        "turn_on_ledge",
        "walk_patrol",
        "stompable",
        "hurts_player",
    },
    components = {
        stompable = {
            destroy_on_stomp = 1,  -- Al ser pisado, se destruye (comportamiento Goomba)
        },
        hurts_player = {
            active = 1,
        },
    },
})

-- =========================================================================
-- Prefab: green_koopa_vanilla (basado en sprite vanilla, ID 0x04)
-- Usa define_vanilla con componente shell_killable (vulnerable a caparazones)
-- y gravedad + patrulla (logica original de SMW).
-- =========================================================================
smw.prefabs.define_vanilla("green_koopa_vanilla", {
    sprite_id = 0x04,  -- Green Koopa
    width = 16,
    height = 16,
    layer = 110,
    use_physics = true,
    use_gravity = true,
    behaviors = {
        "solid_terrain",
        "turn_on_wall",
        "turn_on_ledge",
        "walk_patrol",
        "gravity",
        "shell_killable",
        "stompable",
        "hurts_player",
    },
    components = {
        gravity = { active = 1 },
        walk_patrol = { active = 1 },
        turn_on_wall = { active = 1 },
        turn_on_ledge = { active = 1 },
        shell_killable = { active = 1 },
        stompable = { destroy_on_stomp = 1 },
        hurts_player = { active = 1 },
    },
})

-- Contadores
local shell_count = 0
local goomba_count = 0
local koopa_count = 0

-- Input
smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then
        return
    end

    local cam = smw.camera.get()
    local world_x = cam.x + x - 8
    local world_y = cam.y + y - 12

    if button == 1 then
        -- Spawnea shell desde prefab custom "shell_vanilla"
        local id = smw.prefabs.spawn("shell_vanilla", world_x, world_y)
        if id then
            shell_count = shell_count + 1
            smw.audio.play_sfx("coin_alt")
            smw.entities.set_component_prop(id, "shell", "move_speed", 3.0 + (shell_count * 0.5))
            smw.log(string.format(
                "[prefab_demo] Shell #%d (move_speed=%.1f, state=moving)",
                id, smw.entities.get_component_prop(id, "shell", "move_speed")))
        end
    elseif button == 2 then
        -- Spawnea Goomba vanilla desde prefab "goomba_vanilla"
        local slot = smw.prefabs.spawn_vanilla("goomba_vanilla", world_x, world_y)
        if slot >= 0 then
            goomba_count = goomba_count + 1
            smw.audio.play_sfx("coin_alt")
            smw.log(string.format(
                "[prefab_demo] Goomba vanilla en slot %d (target #%d)", slot, goomba_count))

            -- Demostracion: leer y modificar variables del sprite vanilla desde Lua
            local spr = smw.sprite.get(slot)
            smw.log(string.format(
                "[prefab_demo] Goomba slot=%d x=%d y=%d status=%d spriteid=0x%02X",
                slot, spr.x, spr.y, spr.current_status, spr.spriteid))

            -- Modificar velocidad del Goomba (variables originales de SMW)
            smw.sprite.set(slot, "xspeed", 1)  -- caminar a la derecha
        end
    elseif button == 3 then
        -- Limpiar entidades dinamicas y slots vanilla no persistentes
        local prev = smw.entities.dynamic_count()
        smw.entities.clear_dynamic()
        smw.log(string.format("[prefab_demo] Limpiadas %d entidades dinamicas.", prev))
        shell_count = 0
        goomba_count = 0
        koopa_count = 0
    end
end)

-- Evento: cuando un sprite vanilla es pisado (enemy_stomp)
smw.on("enemy_stomp", function(slot, sprite_id)
    smw.log(string.format("[prefab_demo] Sprite slot=%d (0x%02X) pisado", slot, sprite_id))
end)

-- Evento: cuando el player recibe daño
smw.on("player_hurt", function(powerup_before)
    smw.log(string.format("[prefab_demo] Player herido (powerup antes: %d)", powerup_before))
end)

-- Evento: frame_update - demo de smw.sprite.* y smw.game.*
local frame_counter = 0
smw.on("frame_update", function()
    frame_counter = frame_counter + 1

    -- Demo: aplicar gravedad original de SMW a todos los sprites activos cada frame
    -- (Esto es opcional; el loop original de SMW ya lo hace para sprites legacy)
    local slots = smw.sprite.list()
    for i = 1, #slots do
        local slot = slots[i]
        smw.game.sprite_gravity(slot)  -- Logica original de gravedad de SMW
    end

    -- Demo: cada 300 frames (5 segundos), listar info de sprites activos
    if frame_counter % 300 == 0 then
        smw.log(string.format("[prefab_demo] %d sprites activos en este frame", #slots))
        for i = 1, #slots do
            local slot = slots[i]
            local spr = smw.sprite.get(slot)
            smw.log(string.format(
                "  slot=%d spriteid=0x%02X x=%d y=%d status=%d",
                slot, spr.spriteid, spr.x, spr.y, spr.current_status))
        end
    end
end)

smw.log("[prefab_demo] Listo!")
smw.log("[prefab_demo] Clic izq = shell custom | Clic medio = Goomba vanilla | Clic der = limpiar")
smw.log("[prefab_demo] Tecla 'I' = info sprites | 'H' = daño player | 'K' = matar player")
smw.log("[prefab_demo] Los componentes llaman a logica original de SMW, no reescrita desde 0.")
