// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Need for Speed Carbon: what the shared host and settings menu (engine/x360/host/host.h, overlay/overlay_options.h) ask of the game.
// Each settings row and its proof: docs/settings-audit-carbon.md.
#include <cstdlib>
#include <cstring>
#include "host/host.h"
#include "x360.h"
#include "overlay.h"
#include "frame_steps.h"

// The game's own picture, as it asks for it; the best smooth Resolution Scale: 0, not measured yet.
static constexpr int WIDTH = 1280, HEIGHT = 720, SMOOTH_SCALE = 0;

// The game sees a second pad only when split screen is chosen in the quick race's options (a byte of the front end's settings).
static int pads() { return *guest(0x82C64320) ? 2 : 1; }

// The console drew races without anti-aliasing: the row of that name counts for them too.
static const bool scene_named = (gpu_options.scene_pitch = WIDTH, true);

const HostGame host_game = {"Need for Speed Carbon", pads};

// What each control does, as the game's loading screen names it (its first configuration).
static const OverlayControl CONTROLS[] = {
    {ov::X3_A, "A: handbrake, accept", "Space|Return|Keypad Enter", nullptr},
    {ov::X3_B, "B: nitrous, back", "Escape|Backspace|Left Alt", nullptr},
    {ov::X3_X, "X: Speedbreaker", "Left Shift", nullptr},
    {ov::X3_Y, "Y: crew member", "F", nullptr},
    {ov::X3_LB, "Left bumper: look back", "Q", nullptr},
    {ov::X3_RB, "Right bumper: change camera", "E", nullptr},
    {ov::X3_LT, "Left trigger: brake, reverse", "S", nullptr},
    {ov::X3_RT, "Right trigger: accelerate", "W", nullptr},
    {ov::X3_START, "Start: pause", "P", nullptr},
    {ov::X3_BACK, "Back: reset car", "Tab", nullptr},
    {ov::X3_LCLICK, "Left stick click", "Z", nullptr},
    {ov::X3_RCLICK, "Right stick click", "C", nullptr},
    {ov::X3_UP, "D-pad up: start event", "Up", nullptr},
    {ov::X3_DOWN, "D-pad down", "Down", nullptr},
    {ov::X3_LEFT, "D-pad left", "Left", nullptr},
    {ov::X3_RIGHT, "D-pad right", "Right", nullptr},
    {ov::X3_LSTICK_X, "Left stick: steer", "D", "A"},
    {ov::X3_LSTICK_Y, "Left stick", "Keypad 8", "Keypad 2"},
    {ov::X3_RSTICK_X, "Right stick", "L", "J"},
    {ov::X3_RSTICK_Y, "Right stick: shift up, down", "I", "K"},
};

static void paths(OverlayPaths *out)
{
    out->game = player().game.c_str(), out->saves = player().saves.c_str(), out->logs = player().logs.c_str();
}
static const OverlayGameInfo INFO = {"Need for Speed Carbon", "Xbox 360", OV_PAD_X360, paths, 0};

static const char *const ABOUT[] = {
    "Translated with XenonRecomp (hedge-dev, MIT). Sound decoded by FFmpeg (LGPL). Full credits: the README.",
    "Not affiliated with or endorsed by Electronic Arts or Microsoft.",
    nullptr,
};

static const char *const RATES[] = {"30 (Original)", "60"}, *const RATE_VALUES[] = {"30", "60"};
std::atomic<int> carbon_frame_vblanks{2};     // 2: 30 pictures a second, as the console shows in races
static void set_rate(int choice, int) { carbon_frame_vblanks = host_settings.picture_vblanks = choice ? 1 : 2; }
static const OverlayRow FRAME_RATE = {
    OV_GRAPHICS, "Frame rate", "Frame Rate", "Sets how many pictures the game draws each second. The cars and the race run at the same speed.",
    "60: twice as many pictures, smoother driving, and the car answers sooner.", "60 needs about twice the graphics power.", RATES, 2, 0, 0, 0,
    OVERLAY_PREFIX "_FRAME_RATE", RATE_VALUES, set_rate, 0, 0, 0, 0, 0};

extern "C" {
const OverlayRow *overlay_game_rows(int *count)
{
    static const std::vector<OverlayRow> rows = [] {
        std::vector<OverlayRow> r = host_rows(WIDTH, HEIGHT, SMOOTH_SCALE, ROW_ASPECT | ROW_BLOOM | ROW_MOTION_BLUR | ROW_DETAIL_DISTANCE);
        for (OverlayRow &row : r)
            if (!strcmp(row.label, "Anti-Aliasing"))
                row.what = "Smooths the stair steps on edges. The console drew races without it.",
                row.see = "Calmer wires, fences, roof edges and car outlines. Original: none in races, as on the console.",
                row.risk = "Costs graphics power and memory, the more the higher the Resolution Scale. Needs a restart.";
        for (size_t i = 0; i < r.size(); i++)
            if (r[i].group && !strcmp(r[i].group, "Frame rate"))
            {
                r[i].group = nullptr;
                r.insert(r.begin() + (long)i, FRAME_RATE);
                break;
            }
        return r;
    }();
    *count = (int)rows.size();
    return rows.data();
}
const OverlayGameInfo *overlay_game_info(void) { return &INFO; }
const OverlayControl *overlay_game_controls(int *count) { *count = sizeof CONTROLS / sizeof CONTROLS[0]; return CONTROLS; }
const char *const *overlay_game_about(void) { return ABOUT; }
}
