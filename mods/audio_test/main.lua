-- ============================================================================
-- Mod de prueba: smw.audio.* extendido (AudioClip / AudioSource / AudioListener)
-- Subsistema 4 - Prueba de load_clip / create_source / source_* / listener_*.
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
-- load_clip: WAV del propio mod.
-- ----------------------------------------------------------------------------
local ok = smw.audio.load_clip("beep", "audio/beep.wav")
check(ok == true, "smw.audio.load_clip('beep', 'audio/beep.wav') == true")
ok = smw.audio.load_clip("beep", "audio/inexistente.wav")
check(ok == false, "smw.audio.load_clip(archivo invalido) == false")

-- ----------------------------------------------------------------------------
-- create_source.
-- ----------------------------------------------------------------------------
local src = smw.audio.create_source()
check(type(src) == "number" and src >= 0, "smw.audio.create_source() returns id >= 0")
local src2 = smw.audio.create_source()
check(src2 > src, "dos create_source() devuelven ids distintos")

-- ----------------------------------------------------------------------------
-- source_set_clip / source_play / source_stop.
-- ----------------------------------------------------------------------------
check(smw.audio.source_set_clip(src, "beep") == true, "source_set_clip(src, 'beep') == true")
check(smw.audio.source_set_clip(src, "no_clip") == false, "source_set_clip(clip inexistente) == false")
check(smw.audio.source_set_clip(999999, "beep") == false, "source_set_clip(id invalido) == false")
check(smw.audio.source_play(src) == true, "source_play(src) == true")
check(smw.audio.source_stop(src) == true, "source_stop(src) == true")
check(smw.audio.source_play(999999) == false, "source_play(id invalido) == false")

-- ----------------------------------------------------------------------------
-- source_set_volume / source_set_loop.
-- ----------------------------------------------------------------------------
check(smw.audio.source_set_volume(src, 0.5) == true, "source_set_volume(src, 0.5) == true")
check(smw.audio.source_set_volume(src, -1) == true, "source_set_volume clampa sin crashear")
check(smw.audio.source_set_volume(999999, 1) == false, "source_set_volume(id invalido) == false")
check(smw.audio.source_set_loop(src, true) == true, "source_set_loop(src, true) == true")
check(smw.audio.source_set_loop(src, false) == true, "source_set_loop(src, false) == true")

-- ----------------------------------------------------------------------------
-- source_attach / source_detach / source_set_position.
-- ----------------------------------------------------------------------------
check(smw.audio.source_attach(src, -1) == true, "source_attach(src, -1) == true (desasociar)")
check(smw.audio.source_detach(src) == true, "source_detach(src) == true")
check(smw.audio.source_attach(src, 999999) == true, "source_attach(src, id sin entidad) == true (se valida en mezcla)")
check(smw.audio.source_attach(999999, -1) == false, "source_attach(id invalido) == false")
check(smw.audio.source_set_position(src, 120, 80) == true, "source_set_position(src, 120, 80) == true")
check(smw.audio.source_set_position(999999, 0, 0) == false, "source_set_position(id invalido) == false")

-- ----------------------------------------------------------------------------
-- source_play_one_shot.
-- ----------------------------------------------------------------------------
check(smw.audio.source_play_one_shot(src, "beep") == true, "source_play_one_shot(src, 'beep') == true")
check(smw.audio.source_play_one_shot(src, "no_clip") == false, "source_play_one_shot(clip invalido) == false")
check(smw.audio.source_play_one_shot(999999, "beep") == false, "source_play_one_shot(id invalido) == false")

-- ----------------------------------------------------------------------------
-- listener_set / listener_get / listener_follow_player.
-- ----------------------------------------------------------------------------
smw.audio.listener_set(200, 150)
local lx, ly = smw.audio.listener_get()
check(lx == 200 and ly == 150, "listener_set/get round-trip (200, 150)")
smw.audio.listener_follow_player(true)
smw.audio.listener_follow_player(false)
check(true, "listener_follow_player(true/false) no crashea")

-- ----------------------------------------------------------------------------
-- Resultado final.
-- ----------------------------------------------------------------------------
smw.log(string.format("[audio_test] %d tests, %d failures", tests, failures))
if failures == 0 then
    smw.log("[audio_test] TODAS LAS PRUEBAS PASARON")
else
    smw.log("[audio_test] HAY FALLOS")
end
