-- Mod de demostracion: Colisiones entre entidades custom y sprites vanilla
--
-- Este mod demuestra la Fase 2: entidades custom pueden chocar con sprites
-- vanilla (y viceversa), permitiendo que un caparazon custom golpee a un
-- Goomba vanilla, por ejemplo.
--
-- CONTROLES:
--   Clic izquierdo: spawnea un "shell" custom que se mueve hacia adelante.
--                   Al chocar con cualquier sprite vanilla (Goomba, Koopa,
--                   etc.) lo destruye y el shell desaparece.
--   Clic medio:     spawnea un Goomba vanilla cerca del cursor.
--   Clic derecho:   limpia todas las entidades dinamicas.
--
-- Como el shell es una entidad custom (no un slot legacy), antes de esta fase
-- no podia golpear a enemigos vanilla. Ahora si puede.

smw.gfx.load_png("shell_tex", "gfx/koopa.png")

-- Shell custom: se mueve en linea recta, rebota en paredes, destruye
-- enemigos vanilla al tocarlos y se destruye al ser pisado.
smw.entities.register("shell_custom", {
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
    },

    on_init = function(id, ent)
        local dir = (id % 2 == 0) and 1 or -1
        smw.entities.set(id, "vx", dir * 2.5)
        smw.log(string.format("[collision_demo] Shell #%d spawnado (vx=%d)", id, dir * 2.5))
    end,

    -- Cuando choca con cualquier otra entidad (legacy o dinamica)
    on_entity_collide = function(id, ent, other_slot, other_sprite_id, other_is_dynamic)
        if not other_is_dynamic then
            -- Choco con un sprite vanilla (legacy slot)
            smw.audio.play_sfx("stomp")
            smw.log(string.format(
                "[collision_demo] Shell #%d golpeo sprite vanilla slot=%d id=0x%02X",
                id, other_slot, other_sprite_id))
            smw.entities.destroy(other_slot) -- destruir el enemigo vanilla
        end
        -- Siempre destruir el shell despues del impacto
        smw.entities.destroy(id)
    end,

    -- Si Mario lo pisa, desaparece
    on_stomp = function(id, ent)
        smw.audio.play_sfx("stomp")
        smw.camera.shake(2)
        smw.entities.destroy(id)
        return true
    end,
})

-- Input
smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then
        return
    end

    local cam = smw.camera.get()
    local world_x = cam.x + x - 8
    local world_y = cam.y + y - 12

    if button == 1 then
        local id = smw.entities.spawn("shell_custom", world_x, world_y)
        if id then
            smw.audio.play_sfx("coin_alt")
        end
    elseif button == 2 then
        -- Spawnear un Goomba vanilla como objetivo
        local slot = smw.entities.spawn_vanilla("goomba", world_x, world_y)
        if slot >= 0 then
            smw.audio.play_sfx("coin_alt")
            smw.log(string.format("[collision_demo] Goomba vanilla en slot %d", slot))
        end
    elseif button == 3 then
        local prev = smw.entities.dynamic_count()
        smw.entities.clear_dynamic()
        smw.log(string.format("[collision_demo] Limpiadas %d entidades dinamicas.", prev))
    end
end)

smw.log("[collision_demo] Listo! Clic izq = shell custom | Clic medio = Goomba vanilla | Clic der = limpiar.")
