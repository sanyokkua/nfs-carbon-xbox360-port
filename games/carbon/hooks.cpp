// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Places where this game needs the port's help. All addresses: USA Collector's Edition default.xex (see docs/PORTING-carbon.md).
#include "ppc_recomp_shared.h"
#include "autopilot.h"
#include "frame_steps.h"
#include "host/host.h"
#include "host/picture_edge.h"
#include "x360.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <time.h>
#include <unordered_map>

PPC_FUNC_IMPL(__imp__sub_82452D78);
PPC_FUNC_IMPL(__imp__sub_824680C8);
PPC_FUNC_IMPL(__imp__sub_82529BE0);
PPC_FUNC_IMPL(__imp__sub_824F0418);
PPC_FUNC_IMPL(__imp__sub_826E0088);
PPC_FUNC_IMPL(__imp__sub_825070F0);
PPC_FUNC_IMPL(__imp__sub_824EAE88);
PPC_FUNC_IMPL(__imp__sub_822CE870);
PPC_FUNC_IMPL(__imp__sub_827B7590);

static void multiply(PPCRegister &r, float by) { r.f64 = (float)(r.f64 * by); }

static void put(uint32_t address, float f)
{
    uint32_t v;
    memcpy(&v, &f, sizeof v);
    *guest<be32>(address) = v;
}

// ---- frame time -----------------------------------------------------------------------------------------------------------
// The main loop measures each frame and passes milliseconds (16.16) to its frame function, which rounds them to 1/3600 s and
// adds them up as seconds until a world step of 1/60 s is full. A measured time that wobbles gives frames with no step or two, and
// the rounding alone loses a step every few seconds. So a frame gets whole steps, tied to the vblanks, through all three places.

static int frame_steps;                     // of the frame that runs now; 0: the measured time is kept
static uint32_t frame_clock;                // all of them together, also while the game is paused

PPC_FUNC(sub_82452D78)                      // one frame (r3: ms)
{
    static FrameSteps frames;
    static uint64_t shown;
    const int apart = carbon_frame_vblanks;
    if (apart > 1) shown = gpu_wait_vblank(shown + (uint64_t)apart);
    else if (const uint64_t due = frames.time_given(); due > gpu_vblank_count() + 3) gpu_wait_vblank(due - 3);      // the world never runs ahead of the clock
    const uint64_t vblanks = gpu_vblank_count();
    const uint32_t measured = ctx.r3.u32;
    frame_steps = frames.next(vblanks, measured / 65536.0);
    frame_clock += (uint32_t)frame_steps;
    if (frame_steps) ctx.r3.u64 = (uint32_t)(frame_steps * 1000.0 / 60.0 * 65536.0 + 0.5);
    static const bool log = x360_env("FRAME_LOG");
    if (log) x360_log("frame", "vblank %llu measured %.2f ms steps %d", vblanks, measured / 65536.0, frame_steps);
    autopilot_frame();
    __imp__sub_82452D78(ctx, base);
    frame_steps = 0;
}

PPC_FUNC(sub_824680C8)                      // the frame's time in 1/3600 s and in seconds; also recorded, played back or fixed here
{
    if (ctx.lr == 0x82452DC4 && frame_steps) put(0x82C64F90, 0);        // no rest of an earlier frame: whole steps stay whole
    __imp__sub_824680C8(ctx, base);
}

PPC_FUNC(sub_82529BE0)                      // the world's steps of a frame (f1: its seconds)
{
    constexpr uint32_t LEFT_OVER = 0x82C653B4;
    const double steps = ctx.f1.f64 * 60, whole = std::round(steps);
    if (ctx.lr != 0x82452EA0 || !frame_steps || whole < 1 || std::fabs(steps - whole) > 0.01) return __imp__sub_82529BE0(ctx, base);
    put(LEFT_OVER, 0);
    ctx.f1.f64 = (float)((whole + 0.02) / 60);             // a little more, as the game cuts the count off
    __imp__sub_82529BE0(ctx, base);
    put(LEFT_OVER, 0);
}

// ---- the light trails of nitrous ---------------------------------------------------------------------------------------------
// A car's trail goes through its last three places, and the game adds one with every picture. Those are 2 and 4 steps old at 30 pictures
// a second and only 1 and 2 at 60, half as long a trail. So at 60 the two older ones are taken from a list of our own.
void carbon_light_trail(PPCRegister &view, PPCRegister &car)
{
    constexpr uint32_t MATRICES = 576, PLACES = 768, NEWEST = 816, COUNT = 3;
    struct Place { uint32_t clock; uint8_t matrix[64], place[12]; };
    struct Trail { Place last[8]; uint32_t used; };
    static std::unordered_map<uint32_t, Trail> trails;
    const uint32_t id = *guest<be32>(view.u32 + 8), newest = *guest<be16>(car.u32 + NEWEST);
    if (carbon_frame_vblanks != 1 || (id != 1 && id != 2) || newest >= COUNT) return;
    if (trails.size() > 64) trails.clear();             // cars of earlier races
    Trail &t = trails[car.u32];
    if (t.used && frame_clock - t.last[(t.used - 1) % 8].clock > 4) t.used = 0;         // was not drawn for a while: starts again, as in the game
    if (!t.used || t.last[(t.used - 1) % 8].clock != frame_clock) t.used++;
    Place &now = t.last[(t.used - 1) % 8];
    now.clock = frame_clock;
    memcpy(now.matrix, guest(car.u32 + MATRICES + 64 * newest), sizeof now.matrix);
    memcpy(now.place, guest(car.u32 + PLACES + 16 * newest), sizeof now.place);
    for (uint32_t back = 1; back < COUNT; back++)
        for (uint32_t i = 0; i < std::min(t.used, 8u); i++)
        {
            const Place &old = t.last[(t.used - 1 - i) % 8];
            if (frame_clock - old.clock < back * 2) continue;
            const uint32_t slot = (newest + COUNT - back) % COUNT;
            memcpy(guest(car.u32 + MATRICES + 64 * slot), old.matrix, sizeof old.matrix);
            memcpy(guest(car.u32 + PLACES + 16 * slot), old.place, sizeof old.place);
            break;
        }
}

// ---- the world map's cursor ------------------------------------------------------------------------------------------------
// Moves by a fixed amount with every picture, twice as fast at 60. The amounts were made for 30 pictures a second.
static float of_a_30th() { return *guest<bef32>(0x82C7ABCC) * 30; }                     // the picture's time

void carbon_world_view_cursor(PPCRegister &x, PPCRegister &y) { multiply(x, of_a_30th()), multiply(y, of_a_30th()); }
void carbon_map_cursor(PPCRegister &fixed_part) { multiply(fixed_part, of_a_30th()); }  // the rest of its speed goes by time

// ---- the picture's shape ---------------------------------------------------------------------------------------------------
// Aspect Ratio: the game still draws 1280x720, and the finished picture is stretched to its shape (engine/x360/host/picture_look.h). So the
// world's projection shows more, and what is laid out for 16:9 gets narrower or lower in the middle. Nothing here acts at 16:9.

// The players' views and their mirrors, those the game itself gives the screen's shape; not shadows and reflections.
static bool players_view(uint32_t view)
{
    const uint32_t id = *guest<be32>(view + 8);
    return id == 1 || id == 2 || id == 4 || id == 5 || id == 21;
}

void carbon_view_scale(PPCRegister &view, PPCRegister &x, PPCRegister &y)
{
    const PictureShape s = host_picture_shape();
    if (players_view(view.u32)) multiply(x, s.x), multiply(y, s.y);
}

static float front_end_x = 1, front_end_y = 1;           // the game's own scale of menus and gauges: the edge of its picture is at 1 / scale

void carbon_front_end_scale(PPCRegister &x, PPCRegister &y)
{
    front_end_x = (float)x.f64, front_end_y = (float)y.f64;
    const PictureShape s = host_picture_shape();
    static bool other;                              // also the first time back at 16:9
    if (!s.original() || other) *guest<be32>(0x82C65274) = 0;       // the matrix sent last, known by its address: send this one again
    other = !s.original();
    if (other) multiply(x, s.x), multiply(y, s.y);
}

// The four corners of a menu's or gauge's picture (r3: 32 bytes each: x, y, z, colour, two texture places). The game parks some just
// outside its 16:9 picture, where a picture of another shape would show them.
PPC_FUNC(sub_824F0418)
{
    const uint32_t corners = ctx.r3.u32, lr = (uint32_t)ctx.lr;
    __imp__sub_824F0418(ctx, base);
    const PictureShape s = host_picture_shape();
    if (s.original() || lr != 0x824F09C0 || !(front_end_x > 0 && front_end_y > 0)) return;
    EdgeCorner<8> c[4];
    for (uint32_t i = 0; i < 4; i++)
    {
        const uint32_t at = corners + i * 32;
        c[i].x = *guest<bef32>(at), c[i].y = *guest<bef32>(at + 4);
        for (uint32_t k = 0; k < 4; k++) c[i].value[k] = *guest<uint8_t>(at + 12 + k), c[i].value[4 + k] = *guest<bef32>(at + 16 + k * 4);
    }
    const EdgeCut cut = cut_at_edge(c, s.x < 1 ? 1 / front_end_x : 0, s.y < 1 ? 1 / front_end_y : 0, 1 / front_end_x, 1 / front_end_y);
    if (cut == EdgeCut::GONE)
        for (uint32_t i = 0; i < 4; i++) *guest<bef32>(corners + i * 32) = c[0].x, *guest<bef32>(corners + i * 32 + 4) = c[0].y;       // no area: nothing is drawn
    // A plain cover (a fade, the ground of the title) shows the game's white picture of 32 x 32 from border to border. It hides the scene, so
    // it goes on to the new edge.
    bool changed = cut == EdgeCut::CHANGED, plain = true;
    for (const auto &p : c)
        for (int k = 4; k < 6; k++) plain &= std::fabs(std::fabs(p.value[k] - .5f) - 31 / 64.f) < 1e-4f;
    if (cut == EdgeCut::SAME && plain)
        changed = cover_to_edge(c, .99f / front_end_x, .99f / front_end_y, s.x < 1 ? 1.01f / front_end_x / s.x : 0, s.y < 1 ? 1.01f / front_end_y / s.y : 0);
    if (!changed) return;
    for (uint32_t i = 0; i < 4; i++)
    {
        const uint32_t at = corners + i * 32;
        *guest<bef32>(at) = c[i].x, *guest<bef32>(at + 4) = c[i].y;
        for (uint32_t k = 0; k < 4; k++) *guest<uint8_t>(at + 12 + k) = (uint8_t)std::lround(c[i].value[k]), *guest<bef32>(at + 16 + k * 4) = c[i].value[4 + k];
    }
}

void carbon_mirror_place(PPCRegister &left, PPCRegister &top, PPCRegister &width, PPCRegister &height)    // in screens; the mirror and the talking crew member
{
    const PictureShape s = host_picture_shape();
    if (s.original()) return;
    left.f64 = (float)((left.f64 - 0.5) * s.x + 0.5), top.f64 = (float)((top.f64 - 0.5) * s.y + 0.5);
    multiply(width, s.x), multiply(height, s.y);
}

void carbon_shadow_view(PPCRegister &half_width, PPCRegister &half_height)      // the first a tangent, the second a sine
{
    const PictureShape s = host_picture_shape();
    multiply(half_width, 1 / s.x), multiply(half_height, 1 / s.y);
}

PPC_FUNC(sub_827B7590)                      // a movie starts: it fits itself into this shape
{
    *guest<bef32>(0x820103C0) = host_picture_shape().aspect;
    __imp__sub_827B7590(ctx, base);
}

// ---- effects of the picture ------------------------------------------------------------------------------------------------
PPC_FUNC(sub_825070F0)                      // draws the motion blur over the scene; the game itself leaves it out when nothing moves
{
    if (host_settings.motion_blur) __imp__sub_825070F0(ctx, base);
}

PPC_FUNC(sub_824EAE88)                      // sets one number of an effect (r5: where it is); from the final picture: cfBloomScale
{
    const float strength = host_settings.bloom;
    if (ctx.lr == 0x82507B04 && strength != 1) put(ctx.r5.u32, *guest<bef32>(ctx.r5.u32) * strength);
    __imp__sub_824EAE88(ctx, base);
}

PPC_FUNC(sub_822CE870)                      // how large a view shows things (f1: result); the game picks its models and what it leaves out by it
{
    const bool players = players_view(ctx.r3.u32);
    __imp__sub_822CE870(ctx, base);
    if (players) multiply(ctx.f1, host_settings.detail_distance);
}

// ---- sound ------------------------------------------------------------------------------------------------------------------
// The mixer drops voices when its thread took longer than its share of a console core. Here that only means that macOS ran
// something else for a moment, and a dropped engine sound stays away until the next gear.
PPC_FUNC(sub_826CDBD0) {}

// ---- waits for the GPU -------------------------------------------------------------------------------------------------------
// Direct3D's busy loops call this once a turn to find a hung GPU. After a short spin give the core away.
PPC_FUNC(sub_826E0088)
{
    static thread_local uint64_t spin_start, last_call;
    const uint64_t now = clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
    if (now - last_call > 200000) spin_start = now;
    if (now - spin_start > 20000)
    {
        const timespec pause = {0, 50000};
        nanosleep(&pause, nullptr);
    }
    last_call = clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
    __imp__sub_826E0088(ctx, base);
}
