-- ============================================================================
-- Mod de prueba: smw.sprite.* (acceso total a SpriteSlot desde Lua)
-- Subsistema 1 - Prueba de todos los campos y funciones del sprite slot.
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
-- Spawn: caparazon verde (0x04) junto al jugador.
-- ----------------------------------------------------------------------------
local p = smw.player.get()
local slot = smw.sprite.spawn(0x04, p.xpos + 48, p.ypos)
check(type(slot) == "number" and slot >= 0, "smw.sprite.spawn() returns valid slot")

-- ----------------------------------------------------------------------------
-- get(): tabla completa con todos los campos del SpriteSlot.
-- ----------------------------------------------------------------------------
local ent = smw.sprite.get(slot)
check(type(ent) == "table", "smw.sprite.get() returns table")
check(ent.spriteid == 0x04, "smw.sprite.get().spriteid == 0x04")
check(ent.current_status == 1, "smw.sprite.get().current_status == 1 (init next frame)")
check(ent.status == 1, "smw.sprite.get().status alias works")
check(type(ent.x) == "number", "smw.sprite.get().x is number")
check(type(ent.y) == "number", "smw.sprite.get().y is number")
check(ent.x == p.xpos + 48, "smw.sprite.get().x matches spawn x")
check(ent.y == p.ypos, "smw.sprite.get().y matches spawn y")
check(ent.xspeed == 0 and ent.yspeed == 0, "smw.sprite.get() speeds are zero")

-- ----------------------------------------------------------------------------
-- Getters de conveniencia.
-- ----------------------------------------------------------------------------
check(smw.sprite.x(slot) == p.xpos + 48, "smw.sprite.x() round-trip")
check(smw.sprite.y(slot) == p.ypos, "smw.sprite.y() round-trip")
check(smw.sprite.xspeed(slot) == 0, "smw.sprite.xspeed() == 0")
check(smw.sprite.yspeed(slot) == 0, "smw.sprite.yspeed() == 0")
check(smw.sprite.status(slot) == 1, "smw.sprite.status() == 1")
check(smw.sprite.spriteid(slot) == 0x04, "smw.sprite.spriteid() == 0x04")

-- ----------------------------------------------------------------------------
-- Setters de conveniencia.
-- ----------------------------------------------------------------------------
smw.sprite.set_x(slot, 200)
smw.sprite.set_y(slot, 100)
smw.sprite.set_xspeed(slot, 2)
smw.sprite.set_yspeed(slot, -1)
smw.sprite.set_status(slot, 8)   -- normal
smw.sprite.set_spriteid(slot, 0x0F) -- goomba
check(smw.sprite.x(slot) == 200, "smw.sprite.set_x()")
check(smw.sprite.y(slot) == 100, "smw.sprite.set_y()")
check(smw.sprite.xspeed(slot) == 2, "smw.sprite.set_xspeed()")
check(smw.sprite.yspeed(slot) == -1, "smw.sprite.set_yspeed()")
check(smw.sprite.status(slot) == 8, "smw.sprite.set_status()")
check(smw.sprite.spriteid(slot) == 0x0F, "smw.sprite.set_spriteid()")

-- ----------------------------------------------------------------------------
-- set() por nombre de campo (incluido alias de status).
-- ----------------------------------------------------------------------------
smw.sprite.set(slot, "xspeed", 5)
check(smw.sprite.xspeed(slot) == 5, "smw.sprite.set('xspeed', 5)")
smw.sprite.set(slot, "current_status", 9)
check(smw.sprite.status(slot) == 9, "smw.sprite.set('current_status', 9)")
smw.sprite.set(slot, "status", 8)
check(smw.sprite.status(slot) == 8, "smw.sprite.set('status', 8)")

-- ----------------------------------------------------------------------------
-- Property bits (bits1662 por nombre corto y largo).
-- ----------------------------------------------------------------------------
smw.sprite.set_property(slot, "bits1662", 0x42)
check(smw.sprite.property(slot, "bits1662") == 0x42, "smw.sprite.set/get_property('bits1662')")
smw.sprite.set(slot, "property_bits1662", 0x77)
check(smw.sprite.property(slot, "bits1662") == 0x77, "smw.sprite.set('property_bits1662') round-trip")

-- ----------------------------------------------------------------------------
-- is_active().
-- ----------------------------------------------------------------------------
check(smw.sprite.is_active(slot) == true, "smw.sprite.is_active() == true")

-- ----------------------------------------------------------------------------
-- list(): contiene el slot spawneado.
-- ----------------------------------------------------------------------------
local list = smw.sprite.list()
check(type(list) == "table", "smw.sprite.list() returns table")
local found = false
for _, s in ipairs(list) do
    if s == slot then found = true end
end
check(found, "smw.sprite.list() contains spawned slot")

-- ----------------------------------------------------------------------------
-- kill().
-- ----------------------------------------------------------------------------
check(smw.sprite.kill(slot) == true, "smw.sprite.kill() returns true")
check(smw.sprite.status(slot) == 0, "smw.sprite.kill() sets status 0")
check(smw.sprite.is_active(slot) == false, "smw.sprite.is_active() == false after kill")

-- ----------------------------------------------------------------------------
-- stun(): status 9 con timer de 8 frames.
-- ----------------------------------------------------------------------------
local slot2 = smw.sprite.spawn(0x0D, p.xpos + 96, p.ypos) -- bob_omb
check(type(slot2) == "number" and slot2 >= 0, "smw.sprite.spawn() second sprite")
check(smw.sprite.stun(slot2) == true, "smw.sprite.stun() returns true")
check(smw.sprite.status(slot2) == 9, "smw.sprite.stun() sets status 9")
check(smw.sprite.is_active(slot2) == true, "smw.sprite.is_active() == true while stunned")
smw.sprite.kill(slot2)

-- ----------------------------------------------------------------------------
-- Slots invalidos no crashean.
-- ----------------------------------------------------------------------------
check(smw.sprite.get(999999) == nil, "smw.sprite.get(999999) == nil")
check(smw.sprite.get(-1) == nil, "smw.sprite.get(-1) == nil")
check(smw.sprite.kill(-1) == false, "smw.sprite.kill(-1) == false")
check(smw.sprite.kill(999999) == false, "smw.sprite.kill(999999) == false")
check(smw.sprite.set(999999, "x", 1) == false, "smw.sprite.set() invalid slot == false")

-- ----------------------------------------------------------------------------
-- Resultado final.
-- ----------------------------------------------------------------------------
smw.log(string.format("[sprite_test] %d tests, %d failures", tests, failures))
if failures == 0 then
    smw.log("[sprite_test] TODAS LAS PRUEBAS PASARON")
else
    smw.log("[sprite_test] HAY FALLOS")
end
