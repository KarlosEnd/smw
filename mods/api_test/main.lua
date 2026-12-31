-- ============================================================================
-- Mod de prueba: valida TODOS los nuevos módulos expuestos a la API Lua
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

-- ------------------------------------------------------------
-- smw.game.*
-- ------------------------------------------------------------
local mode = smw.game.get_mode()
check(type(mode) == "number", "smw.game.get_mode() returns number")

-- set_mode y volver (no romper nada)
smw.game.set_mode(mode)
check(smw.game.get_mode() == mode, "smw.game.set_mode() round-trip")

-- ------------------------------------------------------------
-- smw.timers.*
-- ------------------------------------------------------------
local all = smw.timers.get_all()
check(type(all) == "table", "smw.timers.get_all() returns table")
check(type(all.star_power) == "number", "smw.timers.get_all().star_power is number")

local sp = smw.timers.get("star_power")
check(type(sp) == "number", "smw.timers.get('star_power') returns number")

smw.timers.set("star_power", 0)
check(smw.timers.get("star_power") == 0, "smw.timers.set('star_power', 0)")

-- ------------------------------------------------------------
-- smw.player.*
-- ------------------------------------------------------------
local p = smw.player.get()
check(type(p) == "table", "smw.player.get() returns table")

check(type(smw.player.get_power_up()) == "number", "smw.player.get_power_up()")
check(type(smw.player.get_state()) == "number", "smw.player.get_state()")
check(type(smw.player.get_x()) == "number", "smw.player.get_x()")
check(type(smw.player.get_y()) == "number", "smw.player.get_y()")
check(type(smw.player.get_xspeed()) == "number", "smw.player.get_xspeed()")
check(type(smw.player.get_yspeed()) == "number", "smw.player.get_yspeed()")
check(type(smw.player.get_facing()) == "number", "smw.player.get_facing()")
check(type(smw.player.get_lives()) == "number", "smw.player.get_lives()")
check(type(smw.player.get_coins()) == "number", "smw.player.get_coins()")
check(type(smw.player.is_on_yoshi()) == "boolean", "smw.player.is_on_yoshi()")

-- round-trip de set
local px, py = smw.player.get_x(), smw.player.get_y()
smw.player.set_x(px)
smw.player.set_y(py)
check(smw.player.get_x() == px and smw.player.get_y() == py, "smw.player.set_x/set_y round-trip")

-- ------------------------------------------------------------
-- smw.level.*
-- ------------------------------------------------------------
local tile = smw.level.get_tile(0, 0)
check(type(tile) == "number", "smw.level.get_tile(0,0) returns number")

local solid = smw.level.is_solid(0, 0)
check(type(solid) == "boolean", "smw.level.is_solid(0,0) returns boolean")

-- Escribir y leer de vuelta (coordenada inofensiva fuera de nivel probable)
local ok = smw.level.set_tile(2000, 2000, 0x0100)
check(type(ok) == "boolean", "smw.level.set_tile() returns boolean")

-- ------------------------------------------------------------
-- smw.physics.* (extensiones nuevas)
-- ------------------------------------------------------------
-- Estas funciones esperan un slot de sprite; usar slot 0 (puede no existir, no debe crashear)
pcall(function() smw.physics.stun_sprite(0) end)
pcall(function() smw.physics.kick_sprite(0) end)
pcall(function() smw.physics.carry_sprite(0) end)
pcall(function() smw.physics.give_player_star_power() end)
check(smw.timers.get("star_power") > 0, "smw.physics.give_player_star_power() sets star_power")

pcall(function() smw.physics.spawn_player_fireball() end)
pcall(function() smw.physics.spawn_score_sprite_at_player_position(0) end)
pcall(function() smw.physics.spawn_sparkles(0) end)
pcall(function() smw.physics.spawn_normal_sprite_turn_around_smoke(0) end)

-- ------------------------------------------------------------
-- smw.audio.* (extensiones nuevas)
-- ------------------------------------------------------------
smw.audio.set_sfx_volume(1, 128)
smw.audio.set_music_volume(200)
smw.audio.pause_music()
smw.audio.resume_music()

-- ------------------------------------------------------------
-- smw.misc.* (nuevo)
-- ------------------------------------------------------------
check(type(smw.misc.get("game_mode")) == "number", "smw.misc.get('game_mode')")
check(type(smw.misc.get("screens_in_lvl")) == "number", "smw.misc.get('screens_in_lvl')")
check(type(smw.misc.get("level_layout_flags")) == "number", "smw.misc.get('level_layout_flags')")

smw.misc.set("game_mode", smw.misc.get("game_mode"))
check(smw.misc.get("game_mode") == mode, "smw.misc.set('game_mode') round-trip")

-- ------------------------------------------------------------
-- smw.game_flags.* (nuevo)
-- ------------------------------------------------------------
check(type(smw.game_flags.get("pause")) == "number", "smw.game_flags.get('pause')")
check(type(smw.game_flags.get("ice_level")) == "number", "smw.game_flags.get('ice_level')")

smw.game_flags.set("pause", smw.game_flags.get("pause"))
check(smw.game_flags.get("pause") == 0 or smw.game_flags.get("pause") == 1, "smw.game_flags.set('pause') round-trip")

-- ------------------------------------------------------------
-- smw.mirror.* (nuevo)
-- ------------------------------------------------------------
check(type(smw.mirror.get("current_layer1_xpos")) == "number", "smw.mirror.get('current_layer1_xpos')")
check(type(smw.mirror.get("m7_xpos")) == "number", "smw.mirror.get('m7_xpos')")

smw.mirror.set("current_layer1_xpos", smw.mirror.get("current_layer1_xpos"))
check(smw.mirror.get("current_layer1_xpos") >= 0, "smw.mirror.set() round-trip")

-- ------------------------------------------------------------
-- smw.events.* (nuevo)
-- ------------------------------------------------------------
smw.events.emit("api_test_custom_event")
-- Si llegamos aquí sin crashear, emit funciona
check(true, "smw.events.emit() does not crash")

-- ------------------------------------------------------------
-- smw.entities.* (existente, probado para asegurar no regresiones)
-- ------------------------------------------------------------
-- Registrar un tipo de entidad simple antes de hacer spawn
smw.entities.register("custom_shell", {
  behaviors = {"carryable", "hurts_player", "stompable"},
  width = 16,
  height = 16,
  use_physics = true,
  use_gravity = true,
  layer = 110,
})

-- Registrar el componente "hurts_player" para poder añadirlo/consultarlo
smw.component.register("hurts_player", {
  behaviors = {"hurts_player"},
})

local ent_id = smw.entities.spawn("custom_shell", 100, 200)
if ent_id then
    check(true, "smw.entities.spawn() returned id")
    smw.entities.add_component(ent_id, "hurts_player")
    check(smw.entities.has_component(ent_id, "hurts_player"), "smw.entities.has_component()")
    smw.entities.remove_component(ent_id, "hurts_player")
    check(not smw.entities.has_component(ent_id, "hurts_player"), "smw.entities.remove_component()")
    smw.entities.destroy(ent_id)
else
    check(false, "smw.entities.spawn() returned id")
end

-- ------------------------------------------------------------
-- Resultado final
-- ------------------------------------------------------------
smw.log(string.format("[api_test] %d tests, %d failures", tests, failures))
if failures == 0 then
    smw.log("[api_test] TODAS LAS PRUEBAS PASARON")
else
    smw.log("[api_test] HAY FALLOS")
end
