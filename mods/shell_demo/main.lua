-- ============================================================================
-- Mod de demostración: Caparazón con comportamiento vanilla de SMW
-- Máquina de estados en Lua, sincronizada con kick_grace en C++.
-- ============================================================================

local tex_idle = "shell_idle"
local tex_loaded = false

-- Intentar cargar la textura con varias rutas posibles.
for _, cand in ipairs({ "gfx/shell_tex.png", "shell_tex.png", "./gfx/shell_tex.png" }) do
    if smw.gfx.load_png(tex_idle, cand) then
        tex_loaded = true
        smw.log("[shell_demo] Textura cargada: " .. tex_idle .. " (desde '" .. cand .. "')")
        break
    end
end

-- Si no se pudo cargar como shell_idle, intentar como shell_tex (el auto-scan del
-- directorio gfx/ del mod usa el stem del archivo como ID).
if not tex_loaded then
    if smw.gfx.load_png("shell_tex", "gfx/shell_tex.png") then
        tex_idle = "shell_tex"
        tex_loaded = true
        smw.log("[shell_demo] Textura cargada como 'shell_tex' (fallback)")
    end
end

-- Verificar si el auto-scan ya cargó la textura bajo otro nombre.
if not tex_loaded and smw.gfx.has_texture("shell_tex") then
    tex_idle = "shell_tex"
    tex_loaded = true
    smw.log("[shell_demo] Usando textura 'shell_tex' (auto-scan del directorio gfx/)")
end

if not tex_loaded then
    smw.log("[shell_demo] ADVERTENCIA: No se pudo cargar ninguna textura para el caparazón — la entidad no tendrá sprite visible")
end

local KICK_GRACE_FRAMES = 18
local REBOUND_GRACE_FRAMES = 32
local STUN_TIMER_FRAMES = 60
local LETHAL_VX_THRESHOLD = 1.5

local stun_timers = {}
local launched_up = {}

local function is_holding_up()
    if smw.input and smw.input.is_down then
        return smw.input.is_down("up")
    end
    return false
end

local function is_moving_horizontally(ent)
    return math.abs(ent.vx or 0) >= 0.25
end

local function clear_carry_state(id)
    smw.entities.set(id, "is_carried", false)
    smw.physics.set_carry_flags(0, 0)
end

local function set_lethal_damage(id, enabled)
    if enabled then
        smw.entities.add_component(id, "hurts_player")
    else
        smw.entities.remove_component(id, "hurts_player")
    end
end

local function launch_shell_horizontal(id, p)
    launched_up[id] = false
    stun_timers[id] = nil

    smw.entities.set(id, "is_stunned", false)
    smw.entities.set(id, "is_carried", false)
    smw.entities.set(id, "is_kicked", true)
    smw.entities.set(id, "use_physics", true)
    set_lethal_damage(id, false)
    smw.physics.set_carry_flags(0, 0)

    smw.physics.throw_shell(id, false)
    smw.audio.play_sfx("kick")
end

local function launch_shell_up(id)
    launched_up[id] = true
    stun_timers[id] = nil

    smw.entities.set(id, "is_stunned", false)
    smw.entities.set(id, "is_carried", false)
    smw.entities.set(id, "is_kicked", true)
    smw.entities.set(id, "use_physics", true)
    set_lethal_damage(id, false)
    smw.physics.set_carry_flags(0, 0)

    smw.physics.throw_shell(id, true)
    smw.audio.play_sfx("kick")
end

local function grab_shell(id)
    launched_up[id] = false
    stun_timers[id] = nil

    smw.entities.set(id, "is_stunned", false)
    smw.entities.set(id, "is_kicked", false)
    smw.entities.set(id, "is_carried", true)
    smw.entities.set(id, "kick_grace", KICK_GRACE_FRAMES)
    set_lethal_damage(id, false)
    smw.physics.set_carry_flags(1, 1)
    smw.audio.play_sfx("coin_alt")
end

local function stop_shell_stunned(id)
    launched_up[id] = false
    clear_carry_state(id)

    smw.entities.set(id, "is_kicked", false)
    smw.entities.set(id, "is_stunned", true)
    smw.entities.set(id, "kick_grace", KICK_GRACE_FRAMES)
    smw.entities.set(id, "vx", 0)
    set_lethal_damage(id, false)
    stun_timers[id] = STUN_TIMER_FRAMES
end

-- Componente principal del caparazón: estado, física y colisiones.
smw.component.register("shell", {
    behaviors = {
        "gravity",
        "solid_terrain",
        "stompable",
        "shell_killable",
        "carryable",
        "walk_patrol",
        "turn_on_wall",
        "turn_on_ledge",
        -- Comportamientos que faltaban:
        "fireball_killable",   -- bolas de fuego pueden destruir/aturdir el caparazón
        "star_killable",       -- poder de estrella puede destruir el caparazón
    },
    on_stomp = function(id, ent)
        -- Si venía corriendo/kicked, caerle encima lo frena a stunned.
        if ent.is_kicked then
            stop_shell_stunned(id)
            return false
        end

        local p = smw.player.get()
        if smw.physics.is_holding_run() and p.carrying == 0 then
            grab_shell(id)
        else
            launch_shell_horizontal(id, p)
        end
        return false
    end,
    on_entity_collide = function(id, ent, other_slot, other_sprite_id, other_is_dynamic)
        if ent.is_stunned then
            local p = smw.player.get()
            launch_shell_horizontal(id, p)
        end
    end,
    on_fireball_hit = function(id, ent)
        -- Al ser golpeado por un fireball, dejar de patear y aturdirse.
        launched_up[id] = false
        stun_timers[id] = nil
        smw.entities.set(id, "is_stunned", true)
        smw.entities.set(id, "is_kicked", false)
        smw.entities.set(id, "is_carried", false)
        smw.entities.set(id, "kick_grace", KICK_GRACE_FRAMES)
        smw.entities.set(id, "use_physics", false)
        smw.entities.set(id, "vx", 0)
        set_lethal_damage(id, false)
        smw.physics.set_carry_flags(0, 0)
        smw.audio.play_sfx("coin_alt")
        stun_timers[id] = STUN_TIMER_FRAMES
        return true -- suprimir destrucción: el caparazón se queda aturdido
    end,
})

-- Componentes simples (solo flags de comportamiento).
smw.component.register("stompable",      { behaviors = {"stompable"} })
smw.component.register("hurts_player",   { behaviors = {"hurts_player"} })
smw.component.register("shell_killable", { behaviors = {"shell_killable"} })
smw.component.register("carryable",      { behaviors = {"carryable"} })
smw.component.register("fireball_killable", { behaviors = {"fireball_killable"} })
smw.component.register("star_killable",    { behaviors = {"star_killable"} })

smw.animations.create_clip("shell_idle", {
    frames = {{ texture = tex_idle, duration = 0.0 }},
    fps = 10,
    loop = true,
})

smw.entities.register("custom_shell", {
    width = 16,
    height = 16,
    texture = tex_idle,
    layer = 115,
    use_physics = true,
    use_gravity = true,
    behaviors = { "gravity", "solid_terrain", "fireball_killable", "star_killable" },

    on_init = function(id, ent)
        smw.entities.add_component(id, "shell")
        smw.entities.add_component(id, "stompable")
        smw.entities.add_component(id, "shell_killable")
        smw.entities.add_component(id, "carryable")
        smw.entities.add_component(id, "fireball_killable")
        smw.entities.add_component(id, "star_killable")
        smw.animations.play(id, "shell_idle")
    end,

    on_update = function(id, ent)
        smw.animations.set_speed(id, 1.0)

        local stunned = ent.is_stunned
        local carried = ent.is_carried
        local kicked  = ent.is_kicked
        local grace   = smw.entities.get_field(id, "kick_grace") or 0

        if not stunned and not carried and not kicked then
            launched_up[id] = false
            set_lethal_damage(id, false)
            return
        end

        if stunned then
            launched_up[id] = false
            set_lethal_damage(id, false)
            smw.entities.set(id, "use_physics", false)
            smw.physics.sync_to_slot(ent.slot)
            smw.physics.apply_gravity(ent.slot)
            smw.physics.set_y_speed_slope(ent.slot)

            local hit_wall = smw.physics.check_wall(ent.slot)
            local on_ground = smw.physics.check_floor(ent.slot)
            local hit_ceiling = smw.physics.check_ceiling(ent.slot)
            smw.physics.sync_from_slot(ent.slot)

            if hit_wall then
                smw.entities.set(id, "vx", 0)
                smw.physics.sync_to_slot(ent.slot)
            end

            if hit_ceiling then
                smw.entities.set(id, "vy", 1.0)
                smw.physics.sync_to_slot(ent.slot)
            end

            if on_ground then
                smw.entities.set(id, "vx", 0)
                smw.physics.sync_to_slot(ent.slot)
            end

            local timer = stun_timers[id] or STUN_TIMER_FRAMES
            if timer > 0 then
                stun_timers[id] = timer - 1
            else
                smw.entities.set(id, "is_stunned", false)
                smw.entities.set(id, "use_physics", true)
                stun_timers[id] = nil
            end
            return
        end

        if carried then
            launched_up[id] = false
            set_lethal_damage(id, false)
            smw.entities.set(id, "use_physics", false)
            smw.physics.position_next_to_player(ent.slot)
            smw.physics.sync_from_slot(ent.slot)
            smw.physics.sync_to_slot(ent.slot)
            smw.physics.apply_level_collision(ent.slot)
            smw.physics.sync_from_slot(ent.slot)

            local holding_run = smw.physics.is_holding_run()
            local p = smw.player.get()

            if p.state ~= nil and p.state ~= 0 then
                stop_shell_stunned(id)
                return
            end

            if not holding_run then
                if is_holding_up() then
                    launch_shell_up(id)
                else
                    launch_shell_horizontal(id, p)
                end
            end
            return
        end

        if kicked then
            local can_hurt = (not launched_up[id]) and (grace <= 0) and (math.abs(ent.vx) >= LETHAL_VX_THRESHOLD)
            set_lethal_damage(id, can_hurt)

            smw.entities.set(id, "use_physics", false)
            smw.physics.sync_to_slot(ent.slot)
            smw.physics.apply_gravity(ent.slot)

            local hit_wall = smw.physics.check_wall(ent.slot)
            local on_ground = smw.physics.check_floor(ent.slot)
            local hit_ceiling = smw.physics.check_ceiling(ent.slot)
            smw.physics.sync_from_slot(ent.slot)

            if hit_ceiling then
                smw.entities.set(id, "vy", 0)
                smw.physics.sync_to_slot(ent.slot)
            end

            if hit_wall then
                local current_vx = ent.vx
                local rebound_vx = (current_vx >= 0) and -3.25 or 3.25
                launched_up[id] = false
                smw.entities.set(id, "vx", rebound_vx)
                smw.entities.set(id, "vy", ent.vy * 0.5)
                smw.entities.set(id, "kick_grace", REBOUND_GRACE_FRAMES)
                set_lethal_damage(id, false)
                smw.physics.sync_to_slot(ent.slot)
            end

            if on_ground then
                smw.physics.set_y_speed_slope(ent.slot)
                smw.entities.set(id, "vy", 1.0)
                -- Si fue lanzado hacia arriba y ya aterrizó sin velocidad lateral, deja de ser letal.
                if launched_up[id] and math.abs(ent.vx) < 0.25 then
                    launched_up[id] = false
                    smw.entities.set(id, "is_kicked", false)
                    smw.entities.set(id, "use_physics", true)
                    set_lethal_damage(id, false)
                end
                smw.physics.sync_to_slot(ent.slot)
            end
        end
    end,

    on_player_collide = function(id, ent)
        local p = smw.player.get()
        local grace = smw.entities.get_field(id, "kick_grace") or 0
        if grace > 0 then
            return
        end

        if ent.is_stunned then
            if smw.physics.is_holding_run() and p.carrying == 0 then
                grab_shell(id)
            else
                launch_shell_horizontal(id, p)
            end
            return
        end

        if not ent.is_carried and not ent.is_kicked then
            if smw.physics.is_holding_run() and p.carrying == 0 then
                grab_shell(id)
            else
                launch_shell_horizontal(id, p)
            end
            return
        end

        -- Si está en kicked pero NO está corriendo horizontalmente, tratarlo como quieto.
        if ent.is_kicked and not is_moving_horizontally(ent) then
            launched_up[id] = false
            if smw.physics.is_holding_run() and p.carrying == 0 then
                grab_shell(id)
            else
                launch_shell_horizontal(id, p)
            end
        end
    end,

    on_clear = function(id, ent)
        clear_carry_state(id)
        set_lethal_damage(id, false)
        smw.entities.set(id, "kick_grace", 0)
        stun_timers[id] = nil
        launched_up[id] = nil
    end,
})

smw.on("player_hurt", function()
    smw.physics.set_carry_flags(0, 0)
end)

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

smw.log("[shell_demo] Shell vanilla-faithful listo.")
