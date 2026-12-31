-- ============================================================================
-- Mod de prueba: smw.input.key_down(scancode) y evento "key_down"
-- Subsistema 6 - input de teclado desde Lua.
-- Nota: el estado se consulta por API. El evento key_down se dispara al
-- presionar cualquier tecla (pruebalo presionando teclas en el juego).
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

-- key_down(scancode) devuelve booleano (estado actual, sin presionar nada).
check(type(smw.input.key_down(40)) == "boolean", "smw.input.key_down(40) es booleano")
check(type(smw.input.key_down(44)) == "boolean", "smw.input.key_down(44) es booleano")
check(smw.input.key_down(40) == false, "smw.input.key_down(40) == false al inicio")

-- Registrar callback del evento key_down (no crashea al suscribir).
local presses = 0
smw.on("key_down", function(scancode)
    presses = presses + 1
    smw.log(string.format("[key_down] tecla presionada: scancode=%d", scancode))
end)
check(true, "smw.on('key_down', fn) registrado sin crashear")

-- Resultado final.
smw.log(string.format("[key_test] %d tests, %d failures", tests, failures))
if failures == 0 then
    smw.log("[key_test] TODAS LAS PRUEBAS PASARON (presiona teclas para ver el evento key_down)")
else
    smw.log("[key_test] HAY FALLOS")
end
