-- Mod de prueba: Click para spawnear tortugas (Koopa) dinamicas ilimitadas!
-- Demuestra Etapa B (std::vector<Entity*>) sin el limite de 12 sprites del SNES:
--   - Clic izquierdo: spawnea una Koopa dinamica en la posicion del cursor.
--   - Clic derecho:   elimina todas las Koopas dinamicas creadas.
--   - Al pisar o tocar a Mario, la Koopa rebota y reproduce un sonido.

smw.gfx.load_png("koopa_dyn", "gfx/koopa.png")

smw.entities.register("koopa_dyn", {
    width = 16,
    height = 24,
    texture = "koopa_dyn",
    layer = 115,
    use_physics = true,
    use_gravity = true,
    gravity = 0.18,

    on_init = function(id, ent)
        local dir = (id % 2 == 0) and 1 or -1
        smw.entities.set(id, "vx", dir * 0.75)
        smw.entities.set(id, "vy", 0.0) -- Spawn exactamente donde se dio clic (sin brincar hacia arriba)
        smw.entities.set(id, "flip_x", dir < 0)
        -- Guarda la altura de "suelo" virtual un poco debajo del punto de clic
        smw.entities.set_prop(id, "floor_y", ent.y + 40)
        smw.entities.set_prop(id, "cooldown", 0)
    end,

    on_update = function(id, ent)
        local cd = smw.entities.get_prop(id, "cooldown") or 0
        if cd > 0 then
            smw.entities.set_prop(id, "cooldown", cd - 1)
        end

        local cam = smw.camera.get()
        local floor_y = smw.entities.get_prop(id, "floor_y") or (cam.y + 180)

        -- Mantener al menos dentro del rango vertical visible con rebote suave
        if ent.y > floor_y then
            smw.entities.set(id, "y", floor_y)
            smw.entities.set(id, "vy", -2.2)
        end
        if ent.y < cam.y - 32 then
            smw.entities.set(id, "y", cam.y - 32)
            smw.entities.set(id, "vy", 0.5)
        end

        -- Rebote horizontal dentro de los bordes de la camara
        local min_x = cam.x
        local max_x = cam.x + 240
        if ent.x < min_x then
            smw.entities.set(id, "x", min_x)
            smw.entities.set(id, "vx", math.abs(ent.vx))
            smw.entities.set(id, "flip_x", false)
        elseif ent.x > max_x then
            smw.entities.set(id, "x", max_x)
            smw.entities.set(id, "vx", -math.abs(ent.vx))
            smw.entities.set(id, "flip_x", true)
        end
    end,

    on_player_collide = function(id, ent)
        local cd = smw.entities.get_prop(id, "cooldown") or 0
        if cd > 0 then return end
        smw.entities.set_prop(id, "cooldown", 15)
        -- Rebote divertido al chocar con Mario
        smw.entities.set(id, "vx", -ent.vx)
        smw.entities.set(id, "vy", -3.0)
        smw.entities.set(id, "flip_x", ent.vx > 0)
        smw.audio.play_sfx(1, 0x13) -- SFX stomp
        smw.camera.shake(3)
    end,
})

smw.on("mouse_down", function(x, y, button)
    -- No spawnear mientras esta activa una escena de intro
    if smw.scene.is_active() then
        return
    end

    if button == 1 then
        local cam = smw.camera.get()
        local world_x = cam.x + x - 8
        local world_y = cam.y + y - 12
        local id = smw.entities.spawn("koopa_dyn", world_x, world_y)
        if id then
            smw.audio.play_sfx(3, 0x01) -- SFX coin al spawnear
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

smw.log("[koopa_spawner] Listo! Clic izquierdo = spawnear tortuga | Clic derecho = limpiar todas.")
