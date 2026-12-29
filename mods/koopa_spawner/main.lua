-- Mod de prueba: Tortugas (Koopa) dinamicas ILIMITADAS con TODOS los comportamientos SMW!
-- Usa Etapa B (std::vector<Entity*>) + Map16 terrain real + comportamientos reutilizables:
--   - Clic izquierdo: spawnea una Koopa dinamica justo en el cursor.
--   - Clic derecho:   elimina todas las Koopas dinamicas creadas.
--   - Se pausa automaticamente cuando pausas el juego (START).
--   - Camina sobre el suelo/bloques REALES del nivel, gira en paredes y bordes,
--     daña al jugador por los lados, Mario puede pisarla (rebote + SFX stomp),
--     la Estrella, bolas de fuego y caparazones lanzados la derrotan,
--     NO tiene limite de sprites y NO desaparece al salir de pantalla!
--
-- Animaciones:
--   Puedes cargar varios PNG (ej. koopa_walk_0.png, koopa_walk_1.png) y alternar
--   smw.entities.set(id, "texture", tex_name) usando un contador en on_update.

smw.gfx.load_png("koopa_dyn", "gfx/koopa.png")

smw.entities.register("koopa_dyn", {
    width = 16,
    height = 24,
    texture = "koopa_dyn",
    layer = 115,
    use_physics = true,
    use_gravity = true,
    gravity = 0.22,
    -- Preset completo o flags individuales de smw.behaviors:
    behaviors = {
        "gravity",
        "solid_terrain",
        "walk_patrol",
        "turn_on_wall",
        "turn_on_ledge",
        "stompable",
        "hurts_player",
        "star_killable",
        "fireball_killable",
        "shell_killable",
    },

    on_init = function(id, ent)
        local dir = (id % 2 == 0) and 1 or -1
        smw.entities.set(id, "vx", dir * 0.65)
        smw.entities.set(id, "vy", 0.0)
        smw.entities.set(id, "flip_x", dir < 0)
        smw.entities.set_prop(id, "anim_timer", 0)
        smw.entities.set_prop(id, "anim_frame", 0)
    end,

    on_update = function(id, ent)
        -- Ejemplo de contador de animacion (listo para intercambiar frames PNG)
        local t = (smw.entities.get_prop(id, "anim_timer") or 0) + 1
        if t >= 10 then
            t = 0
            local f = ((smw.entities.get_prop(id, "anim_frame") or 0) + 1) % 2
            smw.entities.set_prop(id, "anim_frame", f)
            -- Cuando agregues frames extra:
            -- smw.entities.set(id, "texture", f == 0 and "koopa_walk_0" or "koopa_walk_1")
        end
        smw.entities.set_prop(id, "anim_timer", t)
    end,

    on_stomp = function(id, ent)
        smw.camera.shake(3)
        -- Devuelve false para que el motor elimine la tortuga (o true para evitar borrarla)
        return false
    end,

    on_fireball_hit = function(id, ent)
        smw.audio.play_sfx("kick")
        return false
    end,

    on_shell_hit = function(id, ent)
        smw.camera.shake(2)
        return false
    end,
})

smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then
        return
    end

    if button == 1 then
        local cam = smw.camera.get()
        local world_x = cam.x + x - 8
        local world_y = cam.y + y - 12
        local id = smw.entities.spawn("koopa_dyn", world_x, world_y)
        if id then
            smw.audio.play_sfx("coin_alt")
            smw.log(string.format(
                "[koopa_spawner] Spawn #%d en (%d, %d) | dinamicas=%d | legacy=%d | total=%d",
                id, math.floor(world_x), math.floor(world_y),
                smw.entities.dynamic_count(),
                smw.entities.legacy_count(),
                smw.entities.total_count()
            ))
        end
    elseif button == 3 then
        local prev = smw.entities.dynamic_count()
        smw.entities.clear_dynamic()
        smw.log(string.format("[koopa_spawner] Limpiadas %d tortugas dinamicas.", prev))
    end
end)

smw.log("[koopa_spawner] Listo! Clic izq = Koopa dinamica (todos los comportamientos) | Clic der = limpiar.")
