-- ============================================================================
-- Mod: Menu de Mods (usa el MenuEngine nativo de Super Mario World)
-- Sin coordenadas manuales, sin overlays, sin loops de input:
-- todo se renderiza en la Capa 3 original de File Select (VRAM 0x5000).
-- ============================================================================

smw.menu.register_option("mods", "MODS", function()
    local mods = smw.mods.list()
    local initial = {}
    local items = {}

    for i = 1, #mods do
        local m = mods[i]
        initial[m.id] = m.enabled
        items[#items + 1] = {
            id    = m.id,
            label = m.id,
            value = m.enabled,
        }
    end

    smw.menu.open_submenu(items, function(saved)
        local changed = false
        for _, it in ipairs(saved) do
            if initial[it.id] ~= it.value then
                smw.mods.set_enabled(it.id, it.value)
                changed = true
            end
        end
        if changed then
            smw.log("[mods_menu] Guardado en mods_config.json. Recargando mods...")
            smw.mods.reload()
        end
    end)
end)
