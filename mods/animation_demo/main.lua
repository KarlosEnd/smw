-- Mod de demostracion: Sistema de animaciones automaticas (Fase 1)
--
-- Este mod muestra como usar smw.animations.* para dar animaciones a entidades
-- dinamicas, al estilo Unity (AnimationClip + Animator).
--
-- COMO USAR:
-- 1. Coloca tus frames PNG en mods/animation_demo/gfx/
--    Ejemplo: koopa_walk_0.png, koopa_walk_1.png, koopa_walk_2.png
-- 2. Ejecuta el juego, haz clic izquierdo en el nivel para spawnear una Koopa
--    con animacion de caminado. Cada koopa tiene su propia animacion independiente.
-- 3. Clic derecho para limpiar todas las entidades dinamicas.

-- Cargar frames de animacion (ajusta los nombres a tus archivos PNG)
smw.gfx.load_png("koopa_walk_0", "gfx/koopa_walk_0.png")
smw.gfx.load_png("koopa_walk_1", "gfx/koopa_walk_1.png")

-- Definir un clip de animacion: "caminar" con 2 frames a 10 fps, en bucle
smw.animations.create_clip("koopa_walk", {
    frames = {
        { texture = "koopa_walk_0", duration = 0.0 }, -- usará fps para calcular
        { texture = "koopa_walk_1", duration = 0.0 },
    },
    fps = 10,        -- 10 frames por segundo de juego
    loop = true,     -- se repite indefinidamente
    ping_pong = false,
})

-- Registrar el tipo de entidad
smw.entities.register("koopa_anim", {
    width = 16,
    height = 24,
    texture = "koopa_walk_0",   -- textura inicial (será sobrescrita por la animacion)
    layer = 115,
    use_physics = true,
    use_gravity = true,
    gravity = 0.22,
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
        smw.entities.set(id, "flip_x", dir < 0)

        -- Iniciar la animacion de caminar (por instancia, solo esta entidad)
        smw.animations.play(id, "koopa_walk")
    end,

    on_update = function(id, ent)
        -- Opcional: cambiar velocidad de animacion segun velocidad de movimiento
        local vx = smw.entities.get(id, "vx") or 0
        local speed = math.abs(vx) * 2.0 + 1.0
        smw.animations.set_speed(id, speed)
    end,

    on_stomp = function(id, ent)
        smw.camera.shake(3)
        -- Detener la animacion al morir
        smw.animations.stop(id)
        return false -- dejar que el motor la elimine
    end,

    on_fireball_hit = function(id, ent)
        smw.audio.play_sfx("kick")
        smw.animations.stop(id)
        return false
    end,

    on_shell_hit = function(id, ent)
        smw.camera.shake(2)
        smw.animations.stop(id)
        return false
    end,
})

-- Eventos de animacion (opcional)
smw.on("animation_frame_changed", function(id, clip, frame)
    -- smw.log(string.format("Frame %d de %s en entidad %d", frame, clip, id))
end)

smw.on("animation_ended", function(id, clip, frame)
    smw.log(string.format("Termino animacion %s en entidad %d", clip, id))
end)

-- Input: clic izq = spawnear koopa animada, clic der = limpiar
smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then
        return
    end

    if button == 1 then
        local cam = smw.camera.get()
        local world_x = cam.x + x - 8
        local world_y = cam.y + y - 12
        local id = smw.entities.spawn("koopa_anim", world_x, world_y)
        if id then
            smw.audio.play_sfx("coin_alt")
            smw.log(string.format(
                "[animation_demo] Spawn #%d en (%d, %d) con animacion automatica",
                id, math.floor(world_x), math.floor(world_y)
            ))
        end
    elseif button == 3 then
        local prev = smw.entities.dynamic_count()
        smw.entities.clear_dynamic()
        smw.log(string.format("[animation_demo] Limpiadas %d entidades.", prev))
    end
end)

smw.log("[animation_demo] Listo! Clic izq = Koopa con animacion automatica | Clic der = limpiar.")
