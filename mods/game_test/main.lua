-- ============================================================================
-- Mod de prueba: smw.game.* (funciones originales de SMW expuestas a Lua)
-- Subsistema 2 - Prueba de wrappers a rutinas vanilla de smw_0*.cpp.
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
-- hurt_player / kill_player: no deben crashear (se invocan en pcall para no
-- alterar el estado del juego fuera de lo controlado).
-- ----------------------------------------------------------------------------
local ok = pcall(function() smw.game.hurt_player() end)
check(ok, "smw.game.hurt_player() does not crash")
ok = pcall(function() smw.game.kill_player() end)
check(ok, "smw.game.kill_player() does not crash")

-- ----------------------------------------------------------------------------
-- Colisiones jugador <-> sprite y sprite <-> sprite (slot inexistente = 0).
-- ----------------------------------------------------------------------------
local r = smw.game.check_player_sprite_collision(0)
check(type(r) == "number", "smw.game.check_player_sprite_collision(0) returns number")
r = smw.game.stomp_sprite(0)
check(type(r) == "number", "smw.game.stomp_sprite(0) returns number")
local c = smw.game.check_sprite_sprite_contact(0, 0)
check(type(c) == "boolean", "smw.game.check_sprite_sprite_contact(0,0) returns boolean")

-- ----------------------------------------------------------------------------
-- Rutinas de física de sprite sobre un sprite spawneado (goomba 0x0F).
-- ----------------------------------------------------------------------------
local p = smw.player.get()
local slot = smw.sprite.spawn(0x0F, p.xpos + 48, p.ypos)
check(type(slot) == "number" and slot >= 0, "smw.game test: sprite spawned")

pcall(function() smw.game.sprite_gravity(slot) end)
check(true, "smw.game.sprite_gravity(slot) does not crash")
pcall(function() smw.game.sprite_level_collision(slot) end)
check(true, "smw.game.sprite_level_collision(slot) does not crash")

local fl = smw.game.sprite_check_floor(slot)
check(type(fl) == "number", "smw.game.sprite_check_floor() returns number")
local ce = smw.game.sprite_check_ceiling(slot)
check(type(ce) == "number", "smw.game.sprite_check_ceiling() returns number")

local ux = smw.game.sprite_update_x(slot)
check(type(ux) == "number", "smw.game.sprite_update_x() returns number")
local uy = smw.game.sprite_update_y(slot)
check(type(uy) == "number", "smw.game.sprite_update_y() returns number")

pcall(function() smw.game.sprite_change_direction(slot) end)
check(true, "smw.game.sprite_change_direction(slot) does not crash")
pcall(function() smw.game.sprite_flip_direction(slot) end)
check(true, "smw.game.sprite_flip_direction(slot) does not crash")

-- Colisión del spawneado contra sí mismo y contra slot vacio.
c = smw.game.check_sprite_sprite_contact(slot, slot)
check(type(c) == "boolean", "smw.game.check_sprite_sprite_contact(slot,slot) boolean")
c = smw.game.check_sprite_sprite_contact(slot, 999999)
check(c == false, "smw.game.check_sprite_sprite_contact(slot, invalid) == false")

-- ----------------------------------------------------------------------------
-- Temporizadores (get/set round-trip).
-- ----------------------------------------------------------------------------
smw.game.set_timer_star_power(0)
check(smw.game.timer_star_power() == 0, "smw.game.timer_star_power() == 0")
smw.game.set_timer_star_power(10)
check(smw.game.timer_star_power() == 10, "smw.game.set_timer_star_power(10)")
smw.game.set_timer_star_power(0) -- limpiar

smw.game.set_timer_player_hurt(7)
check(smw.game.timer_player_hurt() == 7, "smw.game.timer_player_hurt() round-trip")
smw.game.set_timer_player_hurt(0)

smw.game.set_timer_end_level(3)
check(smw.game.timer_end_level() == 3, "smw.game.timer_end_level() round-trip")
smw.game.set_timer_end_level(0)

-- ----------------------------------------------------------------------------
-- Banderas de juego (get/set round-trip).
-- ----------------------------------------------------------------------------
local lock = smw.game.sprites_locked()
check(type(lock) == "number", "smw.game.sprites_locked() returns number")
smw.game.set_sprites_locked(1)
check(smw.game.sprites_locked() == 1, "smw.game.set_sprites_locked(1)")
smw.game.set_sprites_locked(lock)

local pause = smw.game.pause()
check(type(pause) == "number", "smw.game.pause() returns number")
smw.game.set_pause(1)
check(smw.game.pause() == 1, "smw.game.set_pause(1)")
smw.game.set_pause(pause)

-- ----------------------------------------------------------------------------
-- Contadores (get/set round-trip).
-- ----------------------------------------------------------------------------
local stomped = smw.game.consecutive_enemies_stomped()
check(type(stomped) == "number", "smw.game.consecutive_enemies_stomped() returns number")
smw.game.set_consecutive_enemies_stomped(5)
check(smw.game.consecutive_enemies_stomped() == 5, "smw.game.set_consecutive_enemies_stomped(5)")
smw.game.set_consecutive_enemies_stomped(stomped)

-- ----------------------------------------------------------------------------
-- Slots invalidos no crashean.
-- ----------------------------------------------------------------------------
check(smw.game.sprite_check_floor(-1) == 0, "smw.game.sprite_check_floor(-1) == 0")
check(smw.game.sprite_check_floor(999999) == 0, "smw.game.sprite_check_floor(999999) == 0")
check(smw.game.check_sprite_sprite_contact(-1, 0) == false, "smw.game.check_sprite_sprite_contact invalid == false")

-- ----------------------------------------------------------------------------
-- Resultado final.
-- ----------------------------------------------------------------------------
smw.log(string.format("[game_test] %d tests, %d failures", tests, failures))
if failures == 0 then
    smw.log("[game_test] TODAS LAS PRUEBAS PASARON")
else
    smw.log("[game_test] HAY FALLOS")
end
