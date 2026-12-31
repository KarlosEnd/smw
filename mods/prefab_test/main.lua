-- ============================================================================
-- Mod de prueba: smw.prefabs.* (prefabs basados en sprites vanilla)
-- Subsistema 3 - Prueba de define_vanilla / spawn_vanilla / list / get.
-- ============================================================================

local failures = 0
local tests = 0

local function check(cond, name)
    tests = tests + 1
    if cond then
        smw.log("[PASS] " .. name)
    else
        failures = failures + 1
        smw.log("[FAIL] " .. name)
    end
end

-- ----------------------------------------------------------------------------
-- define_vanilla con ID numérico.
-- ----------------------------------------------------------------------------
check(smw.prefabs.define_vanilla("goomba_vanilla", {sprite_id = 0x0F}) == true, "define_vanilla(goomba_vanilla, 0x0F)")

-- ----------------------------------------------------------------------------
-- define_vanilla con nombre de sprite (resuelto desde LuaConstants).
-- ----------------------------------------------------------------------------
check(smw.prefabs.define_vanilla("green_koopa", {sprite_id = "green_koopa"}) == true, "define_vanilla con nombre de sprite")

-- ----------------------------------------------------------------------------
-- Auto-mapeo de comportamientos segun sprite_id (caparazon 0x04 -> shell_killable | carryable).
-- kBehavior_ShellKillable = 1<<9 = 0x200, kBehavior_Carryable = 1<<10 = 0x400.
-- ----------------------------------------------------------------------------
local shell_def = smw.prefabs.get("green_koopa")
check(type(shell_def) == "table", "prefabs.get(devuelve tabla)")
check(shell_def.sprite_id == 0x04, "prefabs.get().sprite_id == 0x04")
local beh = shell_def.behaviors
check(type(beh) == "number", "prefabs.get().behaviors es numero")
check((beh & 0x200) ~= 0, "prefabs caparazon tiene shell_killable (0x200)")
check((beh & 0x400) ~= 0, "prefabs caparazon tiene carryable (0x400)")

-- ----------------------------------------------------------------------------
-- spawn_vanilla junto al jugador.
-- ----------------------------------------------------------------------------
local p = smw.player.get()
local slot = smw.prefabs.spawn_vanilla("goomba_vanilla", p.xpos + 64, p.ypos)
check(type(slot) == "number" and slot >= 0, "spawn_vanilla returns slot number")
check(smw.sprite.get(slot).spriteid == 0x0F, "spawned sprite id == 0x0F (goomba)")
check(smw.sprite.is_active(slot) == true, "spawned sprite is active")

-- ----------------------------------------------------------------------------
-- Prefab inexistente: nil + mensaje de error.
-- ----------------------------------------------------------------------------
local res, err = smw.prefabs.spawn_vanilla("no_existe", 0, 0)
check(res == nil and type(err) == "string", "spawn_vanilla(invalido) == nil + mensaje")

-- ----------------------------------------------------------------------------
-- list() contiene los prefabs definidos.
-- ----------------------------------------------------------------------------
local list = smw.prefabs.list()
check(type(list) == "table", "prefabs.list() returns table")
local found_goomba = false
local found_koopa = false
for _, name in ipairs(list) do
    if name == "goomba_vanilla" then found_goomba = true end
    if name == "green_koopa" then found_koopa = true end
end
check(found_goomba, "prefabs.list() contiene goomba_vanilla")
check(found_koopa, "prefabs.list() contiene green_koopa")

-- ----------------------------------------------------------------------------
-- get() de prefab no definido devuelve nil.
-- ----------------------------------------------------------------------------
check(smw.prefabs.get("no_existe") == nil, "prefabs.get(invalido) == nil")

-- ----------------------------------------------------------------------------
-- Resultado final.
-- ----------------------------------------------------------------------------
smw.log(string.format("[prefab_test] %d tests, %d failures", tests, failures))
if failures == 0 then
    smw.log("[prefab_test] TODAS LAS PRUEBAS PASARON")
else
    smw.log("[prefab_test] HAY FALLOS")
end
