-- ============================================================================
-- Mod de prueba: smw.ui.* (elementos de HUD/UI sobre el juego)
-- Subsistema 5 - Prueba de text / rect / image / remove / clear.
-- Nota: comprueba que no crashee y que devuelve ids; el render se ve en
-- pantalla porque smw.ui.* dibuja en overlay_render encima del juego.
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

-- Texto con id automático.
local id1 = smw.ui.text(0, "HOLA SMW UI", 20, 20, 255, 255, 255)
check(type(id1) == "number" and id1 >= 1, "smw.ui.text() auto-id >= 1")

-- Actualizar texto existente por id.
smw.ui.text(id1, "UI texto actualizado", 20, 40, 0, 255, 0)
check(true, "smw.ui.text(id, ...) actualiza sin crashear")

-- Texto con id explícito.
local id2 = smw.ui.text(100, "id explicito", 20, 60, 255, 255, 0)
check(id2 == 100, "smw.ui.text() con id explicit devuelve ese id")

-- Rect.
local id3 = smw.ui.rect(0, 100, 100, 40, 40, 255, 0, 0, 180)
check(type(id3) == "number" and id3 >= 1, "smw.ui.rect() auto-id")

-- Imagen con textura propia del mod.
smw.gfx.load_png("ui_tex", "gfx/shell_tex.png")
local id4 = smw.ui.image(0, "ui_tex", 50, 50)
check(type(id4) == "number" and id4 >= 1, "smw.ui.image() con textura cargada")
local id5 = smw.ui.image(0, "tex_que_no_existe", 50, 90)
check(type(id5) == "number" and id5 >= 1, "smw.ui.image() textura faltante no crashea")

-- Remove.
check(smw.ui.remove(id2) == true, "smw.ui.remove(id) == true")
check(smw.ui.remove(id2) == false, "smw.ui.remove(id ya borrado) == false")
check(smw.ui.remove(999999) == false, "smw.ui.remove(id invalido) == false")

-- Clear.
smw.ui.clear()
check(true, "smw.ui.clear() sin crashear")

-- Resultado final.
smw.log(string.format("[ui_test] %d tests, %d failures", tests, failures))
if failures == 0 then
    smw.log("[ui_test] TODAS LAS PRUEBAS PASARON")
else
    smw.log("[ui_test] HAY FALLOS")
end
