#pragma once

// Headless asset exporter powered by the real SmwSpcPlayer emulator.
// Renders authentic SMW SFX (ch1, ch2, ch3) and music banks (level, overworld,
// credits) directly to 32000 Hz 16-bit stereo PCM .wav files plus audio_map.json.
// Requires LoadAssets() to have been called first; does NOT require an SDL window
// or audio device.
bool ExportSpcAudioToDirectory(const char* out_dir);
