#include "asset_exporter.h"
#include "assets/smw_assets.h"
#include "smw_spc_player.h"
#include "snes/dsp.h"
#include "types.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {
    constexpr int kSpcSampleRate = 32000;
    constexpr int kSpcChannels = 2;
    constexpr int kSpcFramesPerBlock = 534;

    struct SfxName {
        uint8 id;
        const char* slug;
    };

    const char* LookupName(const SfxName* table, size_t count, uint8 id) {
        for (size_t i = 0; i < count; ++i) {
            if (table[i].id == id)
                return table[i].slug;
        }
        return nullptr;
    }

    const SfxName kSfxCh1Names[] = {
        { 0x01, "hit_head" },
        { 0x02, "kick_shell" },
        { 0x03, "feather_bounce" },
        { 0x04, "spin_jump" },
        { 0x05, "pause" },
        { 0x06, "fireball" },
        { 0x07, "shatter_block" },
        { 0x08, "springboard" },
        { 0x09, "bullet_shoot" },
        { 0x0A, "get_powerup" },
        { 0x0B, "reserve_item" },
        { 0x0C, "reserve_drop" },
        { 0x0D, "slide_hit" },
        { 0x0E, "swim" },
        { 0x0F, "hurt_enemy" },
        { 0x10, "magic_spell" },
        { 0x11, "pause_alt" },
        { 0x12, "pause_close" },
        { 0x13, "stomp_1" },
        { 0x14, "stomp_2" },
        { 0x15, "stomp_3" },
        { 0x16, "stomp_4" },
        { 0x17, "stomp_5" },
        { 0x18, "stomp_6" },
        { 0x19, "stomp_7" },
        { 0x1A, "grinder" },
        { 0x1B, "turn_block_hit" },
        { 0x1C, "yoshi_coin" },
        { 0x1D, "running_out_of_time" },
        { 0x1E, "yoshi_tongue" },
        { 0x1F, "yoshi_spit" },
        { 0x20, "thwomp" },
        { 0x21, "yoshi_stomp" },
        { 0x22, "checkpoint" },
        { 0x23, "firework_bang" },
        { 0x24, "yoshi_swallow" },
        { 0x25, "dry_bones_collapse" },
        { 0x26, "castle_switch" },
        { 0x27, "lightning" },
        { 0x28, "boom" },
        { 0x29, "ch1_29" },
        { 0x2A, "ch1_2a" },
    };

    const SfxName kSfxCh2Names[] = {
        { 0x01, "jump" },
        { 0x02, "yoshi_drum_on" },
        { 0x03, "yoshi_drum_off" },
        { 0x04, "yoshi_mount" },
    };

    const SfxName kSfxCh3Names[] = {
        { 0x01, "coin" },
        { 0x02, "hit_item_block" },
        { 0x03, "vine_sprout" },
        { 0x04, "pipe" },
        { 0x05, "1up" },
        { 0x06, "power_up" },
        { 0x07, "cape_spin" },
        { 0x08, "cape_fly" },
        { 0x09, "bowser_flame" },
        { 0x0A, "get_powerup_alt" },
        { 0x0B, "p_switch" },
        { 0x0C, "star_collect" },
        { 0x0D, "ch3_0d" },
        { 0x0E, "switch_palace" },
        { 0x0F, "castle_collapse" },
        { 0x10, "magikoopa_beam" },
        { 0x11, "pause_ch3" },
        { 0x12, "wrong" },
        { 0x13, "correct" },
        { 0x14, "ch3_14" },
        { 0x15, "message_box" },
        { 0x16, "yoshi_coin_alt" },
        { 0x17, "bowser_fire" },
        { 0x18, "ch3_18" },
        { 0x19, "yoshi_egg_hatch" },
        { 0x1A, "get_key" },
        { 0x1B, "ch3_1b" },
        { 0x1C, "ch3_1c" },
        { 0x1D, "hurry_up" },
        { 0x1E, "yoshi_coin_get" },
        { 0x1F, "ch3_1f" },
        { 0x20, "boo_laugh" },
        { 0x21, "yoshi_egg_pop" },
        { 0x22, "midway_gate" },
        { 0x23, "switch_move" },
        { 0x24, "ch3_24" },
        { 0x25, "yoshi_stomp_alt" },
        { 0x26, "ch3_26" },
        { 0x27, "ch3_27" },
        { 0x28, "ch3_28" },
        { 0x29, "ch3_29" },
        { 0x2A, "ch3_2a" },
    };

    const SfxName kLevelMusicNames[] = {
        { 0x01, "overworld_athletic" },
        { 0x02, "overworld_main" },
        { 0x03, "water" },
        { 0x04, "bowser_battle" },
        { 0x05, "boss_battle" },
        { 0x06, "underground" },
        { 0x07, "ghost_house" },
        { 0x08, "castle" },
        { 0x09, "player_down" },
        { 0x0A, "game_over" },
        { 0x0B, "boss_clear" },
        { 0x0C, "course_clear" },
        { 0x0D, "starman" },
        { 0x0E, "p_switch" },
        { 0x0F, "keyhole_clear" },
        { 0x10, "keyhole_clear_alt" },
        { 0x11, "zoom_in" },
        { 0x12, "switch_palace" },
        { 0x13, "yoshi_intro" },
        { 0x14, "bonus_game" },
        { 0x15, "bonus_game_alt" },
        { 0x16, "bowser_phase1" },
        { 0x17, "bowser_phase2" },
        { 0x18, "bowser_phase3" },
        { 0x19, "bowser_zoom_in" },
        { 0x1A, "bowser_clear" },
        { 0x1B, "castle_clear" },
        { 0x1C, "princess_rescued" },
        { 0x1D, "peach_message" },
    };

    const SfxName kOverworldMusicNames[] = {
        { 0x01, "title_screen" },
        { 0x02, "yoshis_island" },
        { 0x03, "donut_plains" },
        { 0x04, "vanilla_dome" },
        { 0x05, "star_road" },
        { 0x06, "forest_of_illusion" },
        { 0x07, "valley_of_bowser" },
        { 0x08, "special_world" },
        { 0x09, "chocolate_island" },
    };

    const SfxName kCreditsMusicNames[] = {
        { 0x01, "credits_main" },
        { 0x02, "credits_cast" },
        { 0x03, "credits_end" },
        { 0x04, "credits_fanfare" },
    };

    bool WriteWav16Stereo(const fs::path& path, const std::vector<int16>& samples, int sample_rate) {
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
        std::ofstream f(path, std::ios::binary);
        if (!f)
            return false;

        uint32 data_bytes = static_cast<uint32>(samples.size() * sizeof(int16));
        uint32 riff_size = 36 + data_bytes;
        uint16 audio_fmt = 1; // PCM
        uint16 num_channels = kSpcChannels;
        uint32 byte_rate = static_cast<uint32>(sample_rate) * num_channels * sizeof(int16);
        uint16 block_align = static_cast<uint16>(num_channels * sizeof(int16));
        uint16 bits_per_sample = 16;
        uint32 fmt_size = 16;

        f.write("RIFF", 4);
        f.write(reinterpret_cast<const char*>(&riff_size), 4);
        f.write("WAVE", 4);
        f.write("fmt ", 4);
        f.write(reinterpret_cast<const char*>(&fmt_size), 4);
        f.write(reinterpret_cast<const char*>(&audio_fmt), 2);
        f.write(reinterpret_cast<const char*>(&num_channels), 2);
        f.write(reinterpret_cast<const char*>(&sample_rate), 4);
        f.write(reinterpret_cast<const char*>(&byte_rate), 4);
        f.write(reinterpret_cast<const char*>(&block_align), 2);
        f.write(reinterpret_cast<const char*>(&bits_per_sample), 2);
        f.write("data", 4);
        f.write(reinterpret_cast<const char*>(&data_bytes), 4);
        f.write(reinterpret_cast<const char*>(samples.data()), data_bytes);
        return f.good();
    }

    struct AudioStats {
        int peak = 0;
        double rms = 0.0;
        int duration_ms = 0;
    };

    AudioStats ComputeStats(const std::vector<int16>& samples) {
        AudioStats st;
        if (samples.empty())
            return st;
        int peak = 0;
        double sum_sq = 0.0;
        for (int16 s : samples) {
            int a = s < 0 ? -static_cast<int>(s) : static_cast<int>(s);
            if (a > peak) peak = a;
            sum_sq += static_cast<double>(s) * static_cast<double>(s);
        }
        st.peak = peak;
        st.rms = std::sqrt(sum_sq / static_cast<double>(samples.size()));
        st.duration_ms = static_cast<int>((samples.size() / kSpcChannels) * 1000 / kSpcSampleRate);
        return st;
    }

    void TrimTrailingSilence(std::vector<int16>& samples, int threshold, int keep_tail_frames) {
        size_t total_frames = samples.size() / kSpcChannels;
        size_t last_nonzero = 0;
        for (size_t i = total_frames; i > 0; --i) {
            size_t base = (i - 1) * kSpcChannels;
            int l = samples[base] < 0 ? -static_cast<int>(samples[base]) : static_cast<int>(samples[base]);
            int r = samples[base + 1] < 0 ? -static_cast<int>(samples[base + 1]) : static_cast<int>(samples[base + 1]);
            if (l > threshold || r > threshold) {
                last_nonzero = i;
                break;
            }
        }
        size_t new_frames = std::min(total_frames, last_nonzero + static_cast<size_t>(keep_tail_frames));
        samples.resize(new_frames * kSpcChannels);
    }

    void ApplyFadeOut(std::vector<int16>& samples, int fade_frames) {
        size_t total_frames = samples.size() / kSpcChannels;
        size_t n = std::min(total_frames, static_cast<size_t>(fade_frames));
        if (n == 0) return;
        size_t start = total_frames - n;
        for (size_t i = 0; i < n; ++i) {
            double gain = 1.0 - static_cast<double>(i) / static_cast<double>(n);
            size_t base = (start + i) * kSpcChannels;
            samples[base] = static_cast<int16>(samples[base] * gain);
            samples[base + 1] = static_cast<int16>(samples[base + 1] * gain);
        }
    }

    SpcPlayer* CreateFreshSpc(const uint8* music_bank) {
        SpcPlayer* spc = SmwSpcPlayer_Create();
        spc->initialize();
        spc->upload(kSpcEngine);
        spc->upload(kSpcSamples);
        spc->upload(music_bank);
        int16 discard[kSpcFramesPerBlock * kSpcChannels];
        for (int i = 0; i < 20; ++i) {
            spc->gen_samples();
            dsp_getSamples(spc->dsp, discard, kSpcFramesPerBlock);
        }
        return spc;
    }

    std::vector<int16> RenderClip(const uint8* music_bank, int port, uint8 id,
                                  int max_blocks, bool stop_on_silence, bool fade_out) {
        SpcPlayer* spc = CreateFreshSpc(music_bank);
        std::vector<int16> out;
        out.reserve(static_cast<size_t>(max_blocks) * kSpcFramesPerBlock * kSpcChannels);
        int16 block[kSpcFramesPerBlock * kSpcChannels];

        // Trigger edge on target port.
        spc->input_ports[port] = id;
        int silent_blocks = 0;
        bool saw_sound = false;

        for (int b = 0; b < max_blocks; ++b) {
            if (b == 4) {
                // Release port after edge has been latched so SFX does not re-trigger.
                spc->input_ports[port] = 0;
            }
            spc->gen_samples();
            dsp_getSamples(spc->dsp, block, kSpcFramesPerBlock);
            out.insert(out.end(), block, block + kSpcFramesPerBlock * kSpcChannels);

            if (stop_on_silence) {
                int block_peak = 0;
                for (int i = 0; i < kSpcFramesPerBlock * kSpcChannels; ++i) {
                    int a = block[i] < 0 ? -static_cast<int>(block[i]) : static_cast<int>(block[i]);
                    if (a > block_peak) block_peak = a;
                }
                if (block_peak > 40) {
                    saw_sound = true;
                    silent_blocks = 0;
                } else if (saw_sound && ++silent_blocks >= 16) {
                    break;
                } else if (!saw_sound && b >= 24) {
                    break;
                }
            }
        }

        delete spc;

        if (stop_on_silence) {
            TrimTrailingSilence(out, 24, kSpcSampleRate / 30);
        } else if (fade_out) {
            ApplyFadeOut(out, kSpcSampleRate / 4);
        }
        return out;
    }

    struct ExportEntry {
        std::string category;
        std::string bank;
        uint8 id;
        std::string name;
        std::string rel_path;
        AudioStats stats;
    };

    void ExportSfxChannel(const fs::path& audio_root, int ch_index, int port,
                          uint8 max_id, const SfxName* names, size_t names_count,
                          std::vector<ExportEntry>& manifest) {
        std::string sub = "sfx_ch" + std::to_string(ch_index);
        for (uint8 id = 1; id <= max_id; ++id) {
            // 6 seconds max (~360 blocks at 534/32000s each)
            std::vector<int16> pcm = RenderClip(kSpcLevelMusicBank, port, id, 360, true, false);
            AudioStats st = ComputeStats(pcm);
            if (st.peak < 20 || st.duration_ms < 20)
                continue;

            const char* slug = LookupName(names, names_count, id);
            char fname[128];
            if (slug)
                std::snprintf(fname, sizeof(fname), "%02x_%s.wav", id, slug);
            else
                std::snprintf(fname, sizeof(fname), "%02x.wav", id);

            fs::path out_path = audio_root / sub / fname;
            if (WriteWav16Stereo(out_path, pcm, kSpcSampleRate)) {
                manifest.push_back(ExportEntry{
                    sub, "level", id, slug ? slug : "",
                    std::string("audio/") + sub + "/" + fname, st
                });
            }
        }
    }

    void ExportMusicBank(const fs::path& audio_root, const char* bank_name, const uint8* bank_data,
                         const SfxName* names, size_t names_count, uint8 max_id,
                         int duration_seconds, bool put_in_subdir,
                         std::vector<ExportEntry>& manifest) {
        int blocks = (duration_seconds * kSpcSampleRate) / kSpcFramesPerBlock;
        std::string sub = put_in_subdir ? (std::string("music/") + bank_name) : "music";
        for (uint8 id = 1; id <= max_id; ++id) {
            // For overworld/credits, only export named IDs to avoid duplicates/pointers to garbage.
            const char* slug = LookupName(names, names_count, id);
            if (!slug && std::strcmp(bank_name, "level") != 0)
                continue;

            std::vector<int16> pcm = RenderClip(bank_data, 2, id, blocks, false, true);
            AudioStats st = ComputeStats(pcm);
            if (st.peak < 40)
                continue;

            char fname[128];
            if (slug)
                std::snprintf(fname, sizeof(fname), "%02x_%s.wav", id, slug);
            else
                std::snprintf(fname, sizeof(fname), "%02x.wav", id);

            fs::path out_path = audio_root / sub / fname;
            if (WriteWav16Stereo(out_path, pcm, kSpcSampleRate)) {
                manifest.push_back(ExportEntry{
                    "music", bank_name, id, slug ? slug : "",
                    std::string("audio/") + sub + "/" + fname, st
                });
            }
        }
    }
}

bool ExportSpcAudioToDirectory(const char* out_dir) {
    if (!out_dir || !out_dir[0])
        return false;

    fs::path root(out_dir);
    fs::path audio_root = root / "audio";
    std::error_code ec;
    fs::create_directories(audio_root, ec);

    printf("[AssetExporter] Exporting SPC700 audio to %s ...\n", audio_root.string().c_str());
    std::vector<ExportEntry> manifest;

    printf("[AssetExporter]   Rendering SFX channel 1 (0x01..0x2A)...\n");
    ExportSfxChannel(audio_root, 1, 0, 0x2A, kSfxCh1Names, std::size(kSfxCh1Names), manifest);

    printf("[AssetExporter]   Rendering SFX channel 2 (0x01..0x04)...\n");
    ExportSfxChannel(audio_root, 2, 1, 0x04, kSfxCh2Names, std::size(kSfxCh2Names), manifest);

    printf("[AssetExporter]   Rendering SFX channel 3 (0x01..0x2A)...\n");
    ExportSfxChannel(audio_root, 3, 3, 0x2A, kSfxCh3Names, std::size(kSfxCh3Names), manifest);

    printf("[AssetExporter]   Rendering Level music bank (0x01..0x1D, 15s each)...\n");
    ExportMusicBank(audio_root, "level", kSpcLevelMusicBank,
                    kLevelMusicNames, std::size(kLevelMusicNames), 0x1D, 15, false, manifest);

    printf("[AssetExporter]   Rendering Overworld music bank (15s each)...\n");
    ExportMusicBank(audio_root, "overworld", kSpcOverworldMusicBank,
                    kOverworldMusicNames, std::size(kOverworldMusicNames), 0x09, 15, true, manifest);

    printf("[AssetExporter]   Rendering Credits music bank (15s each)...\n");
    ExportMusicBank(audio_root, "credits", kSpcCreditsMusicBank,
                    kCreditsMusicNames, std::size(kCreditsMusicNames), 0x04, 15, true, manifest);

    // Write audio_map.json
    fs::path map_path = audio_root / "audio_map.json";
    std::ofstream mf(map_path);
    if (mf) {
        mf << "{\n";
        mf << "  \"sample_rate\": " << kSpcSampleRate << ",\n";
        mf << "  \"channels\": " << kSpcChannels << ",\n";
        mf << "  \"format\": \"PCM_S16LE\",\n";
        mf << "  \"count\": " << manifest.size() << ",\n";
        mf << "  \"entries\": [\n";
        for (size_t i = 0; i < manifest.size(); ++i) {
            const auto& e = manifest[i];
            char hex_id[8];
            std::snprintf(hex_id, sizeof(hex_id), "0x%02X", e.id);
            mf << "    {\n";
            mf << "      \"category\": \"" << e.category << "\",\n";
            mf << "      \"bank\": \"" << e.bank << "\",\n";
            mf << "      \"id\": \"" << hex_id << "\",\n";
            mf << "      \"name\": \"" << e.name << "\",\n";
            mf << "      \"file\": \"" << e.rel_path << "\",\n";
            mf << "      \"duration_ms\": " << e.stats.duration_ms << ",\n";
            mf << "      \"peak\": " << e.stats.peak << ",\n";
            mf << "      \"rms\": " << static_cast<int>(std::round(e.stats.rms)) << "\n";
            mf << "    }" << (i + 1 < manifest.size() ? "," : "") << "\n";
        }
        mf << "  ]\n";
        mf << "}\n";
    }

    printf("[AssetExporter] Done! Exported %zu WAV files -> %s\n",
           manifest.size(), map_path.string().c_str());
    return !manifest.empty();
}
