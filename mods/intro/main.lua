-- ============================================================================
-- Mod de prueba: escena extra de inicio con logo PNG y sonido WAV
-- Para reemplazar los recursos solo cambia estos archivos manteniendo el nombre:
--   mods/intro/gfx/logo.png
--   mods/intro/audio/intro.wav
-- ============================================================================

local LOGO_ID   = "logo"
local SFX_CH    = 3
local SFX_ID    = 0xFE

local FADE_IN   = 30
local HOLD      = 120
local FADE_OUT  = 30
local TOTAL     = FADE_IN + HOLD + FADE_OUT
local MIN_SKIP  = 15

local frame = 0
local sound_played = false

-- Asegura que los recursos estén cargados aunque el mod se mueva de carpeta.
local has_logo = smw.gfx.has_texture(LOGO_ID) or smw.gfx.load_png(LOGO_ID, "gfx/logo.png")
local has_sound = smw.audio.load_sfx(SFX_CH, SFX_ID, "audio/intro.wav")

if (has_logo or has_sound) and not smw.mods.is_reloading() then
    smw.log(string.format("Intro mod activo (logo=%s, audio=%s). Pulsa cualquier boton para saltar.",
        tostring(has_logo), tostring(has_sound)))
    smw.scene.start("intro_demo")
end

-- Actualización por frame de la escena personalizada.
smw.on("scene_update", function(inputs)
    if smw.scene.get_name() ~= "intro_demo" then
        return
    end
    if not sound_played and has_sound then
        sound_played = true
        smw.audio.play_sfx(SFX_CH, SFX_ID)
    end

    if frame >= MIN_SKIP and inputs ~= 0 then
        smw.scene.stop()
        return
    end

    frame = frame + 1
    if frame >= TOTAL then
        smw.scene.stop()
    end
end)

-- Dibujado de la escena personalizada (coords lógicas 256x224; el motor escala automáticamente).
smw.on("scene_render", function(w, h)
    if smw.scene.get_name() ~= "intro_demo" then
        return
    end
    -- Fondo degradado azul oscuro
    smw.scene.gradient(8, 12, 28, 18, 28, 56)

    if not has_logo then
        return
    end

    local tw, th = smw.gfx.texture_size(LOGO_ID)
    if not tw or not th then
        return
    end

    -- Ajuste proporcional dentro del viewport (máx 85% ancho / 75% alto)
    local max_w = math.floor(w * 0.85)
    local max_h = math.floor(h * 0.75)
    local draw_w, draw_h = tw, th
    if draw_w > max_w then
        draw_h = math.floor(draw_h * max_w / draw_w)
        draw_w = max_w
    end
    if draw_h > max_h then
        draw_w = math.floor(draw_w * max_h / draw_h)
        draw_h = max_h
    end

    local opacity = 255
    if frame < FADE_IN then
        opacity = math.floor(frame * 255 / FADE_IN)
    elseif frame >= FADE_IN + HOLD then
        opacity = math.max(0, math.floor((TOTAL - frame) * 255 / FADE_OUT))
    end

    local x = math.floor((w - draw_w) / 2)
    local y = math.floor((h - draw_h) / 2)
    smw.scene.draw_image(LOGO_ID, x, y, draw_w, draw_h, opacity)
end)

-- Ejemplos de hooks de gameplay para verificar el sistema de eventos Lua:
smw.on("level_load", function()
    local p = smw.player.get()
    smw.log(string.format("Nivel cargado! Pos=(%d,%d) Vidas=%d", p.xpos, p.ypos, p.lives))
end)

smw.on("player_jump", function(is_spin)
    if is_spin then
        smw.log("Spin jump!")
    end
end)
