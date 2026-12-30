-- Mod de demostración: Caparazón con comportamiento EXACTO de vanilla SMW
-- Máquina de estados en Lua, usando módulos vanilla de C++ (smw.physics.*).
-- No hay lógica de shell reimplementada en C++; todo el comportamiento
-- de estados (normal/stunned/carried/kicked) se orquesta desde Lua.

-- ========================================================================
-- Constantes y configuración
-- ========================================================================

local tex_idle = "shell_idle"
smw.gfx.load_png(tex_idle, "gfx/shell_tex.png")

-- Tabla de velocidad de kick vanilla (kSprStatus0B_Carried_ShellXSpeed)
-- Valores fijos de SMW: { 0xd2, 0x2e, 0xcc, 0x34 } = { -46, 46, -52, 52 }
-- Indexado por: facing_direction + (riding_yoshi ? 2 : 0)
local KICK_SPEED = { -46, 46, -52, 52 }

-- Estados (equivalentes a vanilla sprite status)
local STATE_NORMAL   = 0  -- caminando por el suelo
local STATE_STUNNED  = 1  -- pisado, quieto en el suelo
local STATE_CARRIED  = 2  -- player lo sostiene
local STATE_KICKED   = 3  -- volando tras ser lanzado

-- Timer de stunned por entity (en vanilla es decrementing_table1540)
local stun_timers = {}

-- ========================================================================
-- Componentes (flags de comportamiento reutilizables de vanilla)
-- ========================================================================

smw.component.register("shell", {
    behaviors = {
        "gravity",
        "solid_terrain",
        "stompable",
        "hurts_player",
        "shell_killable",
        "carryable",
        "walk_patrol",
        "turn_on_wall",
        "turn_on_ledge",
    },
    -- Mario pisó el shell desde arriba → pasar a stunned
    on_stomp = function(id, ent)
        smw.entities.set(id, "is_stunned", true)
        smw.entities.set(id, "is_kicked", false)
        smw.entities.set(id, "is_carried", false)
        smw.entities.set(id, "vx", 0)
        smw.entities.set(id, "vy", 0)
        smw.entities.set(id, "use_physics", false) -- Lua maneja física de stunned
        stun_timers[id] = 60
        smw.audio.play_sfx("kick")
        return false -- no destruir; Lua maneja el estado
    end,

    -- Otro sprite (p. ej. shell lanzado) pega a este shell
    on_entity_collide = function(id, ent, other_slot, other_sprite_id, other_is_dynamic)
        -- Si estoy stunned y me patea un shell lanzado, pasarme a kicked
        if ent.is_stunned then
            local p = smw.player.get()
            local kick_dir = p.facing + (p.riding_yoshi and 2 or 0)
            local kick_speed = smw.physics.get_kick_speed(kick_dir & 3)
            smw.entities.set(id, "is_stunned", false)
            smw.entities.set(id, "is_kicked", true)
            smw.entities.set(id, "is_carried", false)
            smw.entities.set(id, "use_physics", true)
            smw.entities.set(id, "vx", kick_speed / 16.0)
            smw.entities.set(id, "vy", 0)
            smw.audio.play_sfx("kick")
        end
    end,
})

smw.component.register("stompable",    { behaviors = {"stompable"} })
smw.component.register("hurts_player", { behaviors = {"hurts_player"} })
smw.component.register("shell_killable",{ behaviors = {"shell_killable"} })
smw.component.register("carryable",    { behaviors = {"carryable"} })

-- ========================================================================
-- Animación
-- ========================================================================

smw.animations.create_clip("shell_idle", {
    frames = {{ texture = tex_idle, duration = 0.0 }},
    fps = 10,
    loop = true,
})

-- ========================================================================
-- Tipo de entidad: custom_shell
-- ========================================================================

smw.entities.register("custom_shell", {
    width = 16,
    height = 16,
    texture = tex_idle,
    layer = 115,
    use_physics = true,
    use_gravity = true,
    behaviors = { "gravity", "solid_terrain" },

    on_init = function(id, ent)
        smw.entities.add_component(id, "shell")
        smw.entities.add_component(id, "stompable")
        smw.entities.add_component(id, "hurts_player")
        smw.entities.add_component(id, "shell_killable")
        smw.entities.add_component(id, "carryable")
        smw.animations.play(id, "shell_idle")
    end,

    -- Cada frame: máquina de estados del shell (estilo vanilla)
    on_update = function(id, ent)
        smw.animations.set_speed(id, 1.0)

        local stunned = ent.is_stunned
        local carried = ent.is_carried
        local kicked  = ent.is_kicked

        ------------------------------------------------------------------
        -- ESTADO NORMAL: caminando por el suelo (física de C++)
        -- C++ ya aplica gravedad, colisión, caminar, giro en pared/borde.
        ------------------------------------------------------------------
        if not stunned and not carried and not kicked then
            return
        end

        ------------------------------------------------------------------
        -- ESTADO STUNNED: pisado, quieto en el suelo (vanilla 0x09)
        -- Física ligera: gravedad + suelo + freno lento en X.
        -- Nunca daña al player.
        ------------------------------------------------------------------
        if stunned then
            smw.entities.set(id, "use_physics", false)
            smw.physics.sync_to_slot(ent.slot)
            smw.physics.apply_gravity(ent.slot)      -- gravedad vanilla
            smw.physics.set_y_speed_slope(ent.slot)  -- ajuste por pendiente

            local on_ground = smw.physics.check_floor(ent.slot)
            smw.physics.sync_from_slot(ent.slot)

            if on_ground then
                -- Freno lento: xspeed /= 2 cada frame hasta 0 (vanilla)
                local vx = ent.vx
                if vx > 0.05 then
                    vx = vx / 2.0
                    if vx < 0.05 then vx = 0 end
                    smw.entities.set(id, "vx", vx)
                elseif vx < -0.05 then
                    vx = vx / 2.0
                    if vx > -0.05 then vx = 0 end
                    smw.entities.set(id, "vx", vx)
                end
            end

            -- Timer de stunned: volver a normal tras N frames
            local timer = stun_timers[id] or 60
            if timer > 0 then
                stun_timers[id] = timer - 1
            else
                smw.entities.set(id, "is_stunned", false)
                smw.entities.set(id, "use_physics", true)
                stun_timers[id] = nil
            end
            return
        end

        ------------------------------------------------------------------
        -- ESTADO CARRIED: player lo sostiene (vanilla 0x0B)
        -- Posicionar junto al player usando función vanilla de C++.
        -- Nunca daña al player.
        ------------------------------------------------------------------
        if carried then
            smw.entities.set(id, "use_physics", false)
            smw.physics.position_next_to_player(ent.slot)  -- SprStatus0B_Carried_01A0B1
            smw.physics.sync_from_slot(ent.slot)

            -- Si suelta correr → lanzar (kicked)
            if not smw.physics.is_holding_run() then
                smw.entities.set(id, "is_carried", false)
                smw.entities.set(id, "is_kicked", true)
                smw.entities.set(id, "use_physics", true)
                smw.physics.set_carry_flags(0, 0)

                local p = smw.player.get()
                local kick_dir = p.facing + (p.riding_yoshi and 2 or 0)
                local kick_speed = smw.physics.get_kick_speed(kick_dir & 3)
                smw.entities.set(id, "vx", kick_speed / 16.0)
                smw.entities.set(id, "vy", 0)
                smw.audio.play_sfx("kick")
            end
            return
        end

        ------------------------------------------------------------------
        -- ESTADO KICKED: volando tras ser lanzado (vanilla 0x0A)
        -- Física: gravedad + colisión nivel + rebote en paredes.
        -- Daña al player por contacto (manejado en C++ UpdateDynamic).
        -- Se detiene en suelo → volver a normal.
        ------------------------------------------------------------------
        if kicked then
            smw.entities.set(id, "use_physics", false)
            smw.physics.sync_to_slot(ent.slot)
            smw.physics.apply_gravity(ent.slot)      -- gravedad + posición + colisión

            local hit_wall = smw.physics.check_wall(ent.slot)
            local on_ground = smw.physics.check_floor(ent.slot)
            local hit_ceiling = smw.physics.check_ceiling(ent.slot)

            smw.physics.sync_from_slot(ent.slot)

            if hit_wall then
                smw.physics.change_direction(ent.slot)  -- voltear vx
                smw.physics.sync_from_slot(ent.slot)
            end
            if hit_ceiling then
                smw.entities.set(id, "vy", 0)
            end
            if on_ground then
                smw.physics.set_y_speed_slope(ent.slot)
                smw.physics.sync_from_slot(ent.slot)
                -- Si casi parado, volver a normal
                if math.abs(ent.vx) < 0.25 then
                    smw.entities.set(id, "is_kicked", false)
                    smw.entities.set(id, "use_physics", true)
                end
            end
            return
        end
    end,

    -- Colisión con player: pickup / throw (según estado de stunned)
    on_player_collide = function(id, ent)
        local p = smw.player.get()

        if ent.is_stunned then
            -- Pickup: mantener correr (0x40) + no llevar nada + no en Yoshi
            if smw.physics.is_holding_run()
               and p.carrying == 0
               and not p.riding_yoshi then
                smw.entities.set(id, "is_stunned", false)
                smw.entities.set(id, "is_carried", true)
                smw.physics.set_carry_flags(1, 1)
                smw.audio.play_sfx("coin_alt")
            -- Throw: mantener abajo (0x80)
            elseif smw.physics.is_holding_down() then
                smw.entities.set(id, "is_stunned", false)
                smw.entities.set(id, "is_kicked", true)
                smw.entities.set(id, "use_physics", true)
                smw.physics.set_carry_flags(0, 0)

                local kick_dir = p.facing + (p.riding_yoshi and 2 or 0)
                local kick_speed = smw.physics.get_kick_speed(kick_dir & 3)
                smw.entities.set(id, "vx", kick_speed / 16.0)
                smw.entities.set(id, "vy", 0)
                smw.audio.play_sfx("kick")
            end
        end
    end,

    on_clear = function(id, ent)
        smw.physics.set_carry_flags(0, 0)
        stun_timers[id] = nil
    end,
})

-- ========================================================================
-- Input: spawnear caparazón / limpiar
-- ========================================================================

smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then return end

    if button == 1 then
        local cam = smw.camera.get()
        local world_x = cam.x + x - 8
        local world_y = cam.y + y - 8
        local id = smw.entities.spawn("custom_shell", world_x, world_y)
        if id then
            smw.audio.play_sfx("coin_alt")
        end
    elseif button == 3 then
        smw.entities.clear_dynamic()
    end
end)

smw.log("[shell_demo] Shell vanilla-faithful listo. Clic izq = spawnear | Clic der = limpiar")
