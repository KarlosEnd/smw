-- Mod de demostración: Caparazón custom con componentes (Fase 3)
--
-- CONTROLES:
--   Clic izquierdo: spawnea un caparazón custom en el cursor
--   Clic derecho:   limpia todas las entidades dinámicas
--   Cerca del caparazón + mantener correr (X): agarrar el caparazón
--   Soltar correr: lanzar el caparazón en la dirección que mira el player
--
-- El caparazón se comporta como un caparazón vanilla usando solo
-- componentes y flags, sin lógica programada desde cero en Lua.

-- Cargar textura del caparazón (reusa la de collision_demo)
local tex_idle = "shell_idle"
smw.gfx.load_png(tex_idle, "gfx/shell_tex.png")

-- Registrar componentes (definiciones de flags + callbacks Lua opcionales)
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
    on_stomp = function(id, ent)
        smw.audio.play_sfx("kick")
        return false
    end,
    on_entity_collide = function(id, ent, other_slot, other_sprite_id, other_is_dynamic)
        smw.log(string.format("[shell_demo] on_entity_collide id=%d other_slot=%d other_sprite_id=0x%02X other_is_dynamic=%s",
            id, other_slot, other_sprite_id, tostring(other_is_dynamic)))
    end,
})

smw.component.register("stompable", {
    behaviors = {"stompable"},
})

smw.component.register("hurts_player", {
    behaviors = {"hurts_player"},
})

smw.component.register("shell_killable", {
    behaviors = {"shell_killable"},
})

smw.component.register("carryable", {
    behaviors = {"carryable"},
})

smw.component.register("yoshi_eatable", {
    behaviors = {},
    on_player_collide = function(id, ent)
        local p = smw.player.get()
        if p.riding_yoshi then
            smw.audio.play_sfx("eat")
            smw.entities.destroy(id)
        end
    end,
})

-- Registrar animación idle del caparazón
smw.animations.create_clip("shell_idle", {
    frames = {{ texture = tex_idle, duration = 0.0 }},
    fps = 10,
    loop = true,
})

-- Registrar el tipo de entidad "custom_shell"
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
        smw.entities.add_component(id, "yoshi_eatable")

        smw.animations.play(id, "shell_idle")
        smw.log("[shell_demo] Caparazón custom spawneado #" .. id)
    end,

    on_update = function(id, ent)
        smw.animations.set_speed(id, 1.0)
    end,

    on_stomp = function(id, ent)
        smw.audio.play_sfx("stomp")
        return false
    end,

    on_player_collide = function(id, ent)
        local p = smw.player.get()
        smw.log(string.format("[shell_demo] on_player_collide id=%d yoshi=%s", id, tostring(p.riding_yoshi)))
    end,

    on_entity_collide = function(id, ent, other_slot, other_sprite_id, other_is_dynamic)
        smw.log(string.format("[shell_demo] on_entity_collide id=%d other_slot=%d other_sprite_id=0x%02X other_is_dynamic=%s",
            id, other_slot, other_sprite_id, tostring(other_is_dynamic)))
    end,
})

-- Input: clic izq = spawnea caparazón custom, clic der = limpiar
smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then
        return
    end

    if button == 1 then
        local cam = smw.camera.get()
        local world_x = cam.x + x - 8
        local world_y = cam.y + y - 8
        local id = smw.entities.spawn("custom_shell", world_x, world_y)
        if id then
            smw.audio.play_sfx("coin_alt")
            smw.log("[shell_demo] Spawn caparazón #" .. id .. " en (" .. math.floor(world_x) .. ", " .. math.floor(world_y) .. ")")
        end
    elseif button == 3 then
        local prev = smw.entities.dynamic_count()
        smw.entities.clear_dynamic()
        smw.log("[shell_demo] Limpiadas " .. prev .. " entidades.")
    end
end)

smw.log("[shell_demo] Listo! Clic izq = Caparazón custom | Clic der = limpiar. Cerca + correr = agarrar.")
