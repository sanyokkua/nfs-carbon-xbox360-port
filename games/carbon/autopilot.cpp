// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// For tests: CARBON_TEST_DRIVE=1 drives the player's car by a fixed plan, step by step, so runs at two frame rates can be compared.
// CARBON_AUTOPILOT=1 lets the game's own driver steer the player's car in races, and the log tells laps and finishes.
// The functions are those behind the game's scripts (registered by name in 0x823FACF8: ForceAIControl and others).
#include "host/motion_log.h"
#include "autopilot.h"
#include "x360.h"
#include <cmath>
#include <cstdlib>
#include <cstring>

PPC_FUNC_IMPL(__imp__sub_824044B8);         // NotifyRaceFinished
PPC_FUNC_IMPL(__imp__sub_824040C8);         // NotifyLapFinished
PPC_FUNC_IMPL(__imp__sub_82405F28);         // StartRace
PPC_FUNC_IMPL(__imp__sub_82529AE0);

static float number(uint32_t address)
{
    const uint32_t v = *guest<be32>(address);
    float f;
    memcpy(&f, &v, sizeof f);
    return f;
}
static float sim_time() { return number(0x82C1326C); }

static bool racing;                         // StartRace was called
static float race_start;                    // the race's time then

// Only between the start signal and the next race: a car given to the game's driver while the race is set up hangs 1 m under the road.
void autopilot_frame()
{
    static const bool on = getenv("CARBON_AUTOPILOT") && atoi(getenv("CARBON_AUTOPILOT"));
    static int frames;
    if (!on) return;
    if (sim_time() < race_start) racing = false;            // the clock began again: another race is set up
    if (!racing || ++frames % 60) return;
    guest_call(0x82408648, {0});            // ForceAIControl of the first player
}

struct CarState { bool found; float speed, x, y, z; };         // m/s, metres

static CarState players_car(PPCContext &ctx, uint8_t *base)
{
    const auto method = [](uint32_t object, uint32_t offset) -> uint32_t { return *guest<be32>(*guest<be32>(object) + offset); };
    PPCContext own = ctx;                   // the caller's registers stay as they are
    const auto call = [&](uint32_t object, uint32_t offset) {
        own.r3.u64 = object;
        (PPC_LOOKUP_FUNC(base, method(object, offset)))(own, base);
        return own.r3.u32;
    };
    const uint32_t car = (uint32_t)guest_call(0x824084F0, {0});         // of the first player
    const uint32_t place = car ? call(car, 96) : 0, body = car ? call(car, 84) : 0;
    if (!place || !body) return {};
    call(body, 44);                         // f1: its speed
    return {true, (float)own.f1.f64, number(place), number(place + 4), number(place + 8)};
}

static int moving, waited;                  // world steps since the car began to move (0: it stands) and since the start

// The plan counts from the car's first movement, so a start signal one step earlier or later changes nothing.
static void test_drive(PPCContext &ctx, uint8_t *base, const CarState &car)
{
    if (!racing) return;
    if (moving || (++waited > 120 && car.speed > 0.5f)) moving++;
    PPCContext own = ctx;
    const float t = (float)moving / 60;
    const auto set = [&](PPCFunc *function, float value) { own.f1.f64 = value; function(own, base); };
    set(sub_82409730, t > 12 && t < 13 ? 0.0f : 1.0f);              // gas
    set(sub_824097A8, t > 12 && t < 13 ? 1.0f : 0.0f);              // brake
    set(sub_82409820, t > 7 && t < 7.5f ? 1.0f : 0.0f);             // handbrake
    set(sub_824096B8, t < 2 ? 0 : 0.4f * sinf((t + 3) * 0.8f));     // steering
}

// CARBON_CAR_LOG=<n>: speed and place of the player's car every n world steps (1/60 s each), to compare runs at different frame rates.
PPC_FUNC(sub_82529AE0)                      // begins one step of the world
{
    static const int every = getenv("CARBON_CAR_LOG") ? atoi(getenv("CARBON_CAR_LOG")) : 0;
    static const bool planned = getenv("CARBON_TEST_DRIVE") && atoi(getenv("CARBON_TEST_DRIVE"));
    static uint32_t steps;
    const bool log = every > 0 && ++steps % (uint32_t)every == 0;
    if (log || planned || motion_log_on())
        if (const CarState car = players_car(ctx, base); car.found)
        {
            if (planned) test_drive(ctx, base, car);
            if (motion_log_on()) motion_log.step(car.speed / 60);
            if (log || moving == 1) x360_log("car", "%.3f %.4f %.4f %.4f %.4f %d", sim_time(), car.speed, car.x, car.y, car.z, moving);
        }
    __imp__sub_82529AE0(ctx, base);
}

PPC_FUNC(sub_82405F28)
{
    x360_log("race", "start at %.2f s", sim_time());
    racing = true, race_start = sim_time(), moving = waited = 0;
    __imp__sub_82405F28(ctx, base);
}
PPC_FUNC(sub_824040C8)
{
    x360_log("race", "lap done at %.2f s, racer %08X", sim_time(), ctx.r3.u32);
    __imp__sub_824040C8(ctx, base);
}
PPC_FUNC(sub_824044B8)
{
    x360_log("race", "finish at %.2f s, racer %08X", sim_time(), ctx.r3.u32);
    __imp__sub_824044B8(ctx, base);
}
