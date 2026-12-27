#pragma once

#include "types.h"
#include "variables.h"

// Zero-overhead C++ singleton proxy for controller and audio I/O state.
// Backed directly by g_ram so layout and snapshot comparison remain
// 100% identical to the original C code.
struct Io_t {
    uint8& controller_hold1() { return io_controller_hold1; }
    uint8& controller_press1() { return io_controller_press1; }
    uint8& controller_hold2() { return io_controller_hold2; }
    uint8& controller_press2() { return io_controller_press2; }
    uint8& controllers_plugged_in() { return io_controllers_plugged_in; }
    uint8& controller_hold1_copyp1() { return io_controller_hold1_copyp1; }
    uint8& controller_hold1_copyp2() { return io_controller_hold1_copyp2; }
    uint8& controller_hold2_copyp1() { return io_controller_hold2_copyp1; }
    uint8& controller_hold2_copyp2() { return io_controller_hold2_copyp2; }
    uint8& controller_press1_copyp1() { return io_controller_press1_copyp1; }
    uint8& controller_press1_copyp2() { return io_controller_press1_copyp2; }
    uint8& controller_press2_copyp1() { return io_controller_press2_copyp1; }
    uint8& controller_press2_copyp2() { return io_controller_press2_copyp2; }
    uint8& p1_ctrl_disable_lo() { return io_p1_ctrl_disable_lo; }
    uint8& p2_ctrl_disable_lo() { return io_p2_ctrl_disable_lo; }
    uint8& p1_ctrl_disable_hi() { return io_p1_ctrl_disable_hi; }
    uint8& p2_ctrl_disable_hi() { return io_p2_ctrl_disable_hi; }
    uint8& sound_ch1() { return io_sound_ch1; }
    uint8& sound_ch2() { return io_sound_ch2; }
    uint8& music_ch1() { return io_music_ch1; }
    uint8& sound_ch3() { return io_sound_ch3; }
    uint8& copy_of_music_ch1() { return io_copy_of_music_ch1; }
};

extern Io_t io;
