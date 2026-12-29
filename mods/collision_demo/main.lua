-- Mod de demostracion: Hereder del caparazon/koopa vanilla con hooks Lua
--
-- Este mod muestra como spawnear un sprite VANILLA real del juego original
-- (spawn_vanilla) y personalizarlo por instancia con hooks Lua, sin tocar
-- la logica global del juego.
--
-- Cada sprite spawneado herede TODA la logica original de SMW:
--   - Koopa verde: camina, gira en paredes y bordes, se puede patear,
--     convertirse en caparazon, ser stompeado, etc.
--   - El caparazon (estado del koopa) mata enemigos al ser pateado y lanzado
--
-- CONTROLES:
--   Clic izquierdo: spawnea un Koopa Verde vanilla en el cursor
--   Clic medio:     spawnea un Goomba vanilla como objetivo
--   Clic derecho:   limpia hooks de slots y entidades dinamicas

local koopa_count = 0

-- Input: clic izq = spawnear koopa vanilla, clic medio = Goomba objetivo, clic der = limpiar
smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then
        return
    end

    local cam = smw.camera.get()
    local world_x = cam.x + x - 8
    local world_y = cam.y + y - 12

    if button == 1 then
        -- Spawnear Koopa Verde VANILLA (0x04) real del juego original
        -- Herede TODA la logica de SMW: movimiento, caparazon, patear, stomp, etc.
        local slot = smw.entities.spawn_vanilla("green_koopa", world_x, world_y)
        if slot >= 0 then
            koopa_count = koopa_count + 1

            -- Override por instancia: velocidad custom (no afecta a otros koopas)
            smw.entities.set(slot, "vx", 1.5)

            -- Hook de actualizacion por instancia (se ejecuta junto con la IA vanilla)
            smw.entities.set_hooks(slot, {
                disable_ai = false,  -- dejar que la IA vanilla del koopa siga funcionando
                on_update = function(s)
                    -- Logica custom por instancia sin reemplazar la vanilla
                    -- Ejemplo: podrías leer el estado actual del sprite aquí
                end,
            })

            smw.audio.play_sfx("coin_alt")
            smw.log(string.format(
                "[collision_demo] Koopa vanilla #%d spawneado en slot %d (hereda logica original SMW)",
                koopa_count, slot))
            smw.log(string.format(
                "[collision_demo] Patealo para que se convierta en caparazon y mate enemigos."))
        end
    elseif button == 2 then
        -- Spawnear un Goomba vanilla como objetivo para que el caparazon lo mate
        local slot = smw.entities.spawn_vanilla("goomba", world_x, world_y)
        if slot >= 0 then
            smw.audio.play_sfx("coin_alt")
            smw.log(string.format("[collision_demo] Goomba vanilla en slot %d (objetivo)", slot))
        end
    elseif button == 3 then
        -- Limpiar todos los hooks de slots y entidades dinamicas
        smw.entities.clear_dynamic()
        smw.log("[collision_demo] Hooks y entidades limpiados.")
        koopa_count = 0
    end
end)

smw.log("[collision_demo] Listo! Clic izq = Koopa vanilla (hereda logica original) | Clic medio = Goomba objetivo | Clic der = limpiar.")
smw.log("[collision_demo] Cada koopa se puede modificar por instancia (velocidad, hooks) sin afectar a los demas.")
smw.log("[collision_demo] Patea el koopa para convertirlo en caparazon: el caparazon mata enemigos al tocarlos (logica vanilla original).")
