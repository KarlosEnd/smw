-- Mod de prueba: Click para spawnear tortugas REALES de Super Mario World
-- con TODO su comportamiento original (caminar, pisar, caparazon, Yoshi, bloques, etc.)!
--
-- Nota: usa los 12 slots originales del SNES via smw.entities.spawn_vanilla().
-- Para evitar conflicto de clic con "koopa_spawner", desactiva uno y activa el otro
-- cambiando "enabled": true/false en mod.json.
--
--   - Clic izquierdo: spawnea Koopa Verde real (ID 0x04) en el cursor.
--   - Clic central:   spawnea Koopa Roja real (ID 0x05) en el cursor.
--   - Clic derecho:   elimina las tortugas vanilla activas (slots 0..11 con ID 0x04/0x05).

smw.on("mouse_down", function(x, y, button)
    if smw.scene.is_active() then
        return
    end

    if button == 1 or button == 2 then
        local sprite_id = (button == 2) and 0x05 or 0x04
        local cam = smw.camera.get()
        local world_x = cam.x + x - 8
        local world_y = cam.y + y - 16
        local slot = smw.entities.spawn_vanilla(sprite_id, world_x, world_y, { persistent = true })
        if slot >= 0 then
            smw.audio.play_sfx(3, 0x01)
            smw.log(string.format(
                "[vanilla_koopa_spawner] Spawn Koopa 0x%02X en slot %d (%d, %d) | legacy=%d (pool dinamico)",
                sprite_id, slot, math.floor(world_x), math.floor(world_y),
                smw.entities.legacy_count()
            ))
        else
            smw.audio.play_sfx(3, 0x12) -- sonido "wrong" cuando los 12 slots estan llenos
            smw.log("[vanilla_koopa_spawner] Sin slots libres (limite original de 12 sprites SNES).")
        end
    elseif button == 3 then
        local cleared = 0
        local list = smw.entities.list()
        for _, ent in ipairs(list) do
            if not ent.dynamic and (ent.sprite_id == 0x04 or ent.sprite_id == 0x05) then
                smw.entities.destroy(ent.slot)
                cleared = cleared + 1
            end
        end
        smw.log(string.format("[vanilla_koopa_spawner] Eliminadas %d tortugas vanilla.", cleared))
    end
end)

smw.log("[vanilla_koopa_spawner] Listo! Clic izq=Koopa Verde | Clic medio=Koopa Roja | Clic der=limpiar.")
