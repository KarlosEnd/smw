-- Mod de demostracion: Colisiones entre entidades custom y sprites vanilla
--
-- Este mod demuestra la Fase 2: entidades custom pueden chocar con sprites
-- vanilla (y viceversa), con comportamiento de caparazon vanilla real:
--   - Mata enemigos al tocarlos (como un caparazon lanzado)
--   - NO se destruye al chocar con un enemigo (sigue su camino)
--   - Si Mario lo pisa, se queda "stunned" (quieto) en lugar de desaparecer
--   - Si esta "stunned" y Mario lo toca de lado, se relanza como caparazon
--
-- CONTROLES:
--   Clic izquierdo: spawnea un shell custom que se mueve hacia adelante.
--                   Mata a cualquier enemigo vanilla que toque.
--   Clic medio:     spawnea un Goomba vanilla como objetivo.
--   Clic derecho:   limpia todas las entidades dinamicas.

smw.gfx.load_png("shell_tex", "gfx/shell_tex.png")

-- Shell custom con comportamiento de caparazon vanilla real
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
        "hurts_player",   -- daña al player si lo toca por el lado mientras se mueve
    },

    on_init = function(id, ent)
        local dir = (id % 2 == 0) and 1 or -1
        smw.entities.set(id, "vx", dir * 2.5)
        smw.entities.set(id, "vy", 0)
        smw.entities.set_prop(id, "state", "moving")  -- moving | stunned
        smw.log(string.format("[collision_demo] Shell #%d spawnado (vx=%d)", id, dir * 2.5))
    end,

    -- Cuando choca con cualquier otra entidad (legacy o dinamica)
    on_entity_collide = function(id, ent, other_slot, other_sprite_id, other_is_dynamic)
        local state = smw.entities.get_prop(id, "state")
        if state ~= "moving" then
            return  -- si esta stunned, no mata nada
        end

        if not other_is_dynamic then
            -- Choco con un sprite vanilla (legacy slot) -> matarlo como caparazon vanilla
            smw.audio.play_sfx("stomp")
            smw.log(string.format(
                "[collision_demo] Shell #%d mató sprite vanilla slot=%d id=0x%02X",
                id, other_slot, other_sprite_id))
            smw.entities.destroy(other_slot)  -- destruir el enemigo vanilla, NO al shell
        else
            -- Choco con otra entidad custom -> destruir ambas (o solo la otra)
            smw.audio.play_sfx("stomp")
            smw.log(string.format(
                "[collision_demo] Shell #%d choco con custom id=%d",
                id, other_slot))
            smw.entities.destroy(other_slot)
        end
        -- IMPORTANTE: NO destruir el shell. Sigue su camino como un caparazon vanilla.
    end,

    -- Si Mario lo pisa desde arriba -> ponerlo "stunned" (quieto), no destruirlo
    on_stomp = function(id, ent)
        smw.audio.play_sfx("stomp")
        smw.camera.shake(2)
        smw.entities.set(id, "vx", 0)
        smw.entities.set(id, "vy", 0)
        smw.entities.set_prop(id, "state", "stunned")
        smw.entities.remove_behavior(id, "hurts_player")  -- quieto, no daña al player
        smw.log(string.format("[collision_demo] Shell #%d stunned por Mario", id))
        return true  -- no dejar que el motor lo destruya
    end,

    -- Contacto con el player (lado/abajo) mientras se mueve -> dañar al player
    on_player_collide = function(id, ent)
        local state = smw.entities.get_prop(id, "state")
        if state == "moving" then
            -- El shell esta en movimiento y golpea al player -> player se lastima
            smw.audio.play_sfx("hurt")
            smw.log(string.format("[collision_demo] Shell #%d golpeo al player", id))
            -- player.Hurt() ya se llama automáticamente por kBehavior_HurtsPlayer
            -- antes de este callback. Aqui solo logueamos.
        elseif state == "stunned" then
            -- Si esta quieto y el player lo toca de lado, relanzarlo como caparazon
            local cam = smw.camera.get()
            local player = smw.player.get()
            local dir = (player.xpos or 0) < (ent.x or 0) and -1 or 1
            smw.entities.set(id, "vx", dir * 2.5)
            smw.entities.set_prop(id, "state", "moving")
            smw.entities.add_behavior(id, "hurts_player")  -- otra vez en movimiento, daña al player
            smw.audio.play_sfx("kick")
            smw.log(string.format("[collision_demo] Shell #%d relanzado (dir=%d)", id, dir))
        end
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
smw.log("[collision_demo] El shell mata enemigos al tocarlos pero NO muere al chocar. Pisaselo para dejarlo quieto (stunned).")
