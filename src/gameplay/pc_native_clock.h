/* Rational native update clock; independent of the 60 Hz console interrupts.
 * Keep one schedule across update boundaries; retain fractional deadlines.
 * Dropped deadlines advance to the next slot instead of creating a burst. */
#ifndef TSFP_PC_NATIVE_CLOCK_H
#define TSFP_PC_NATIVE_CLOCK_H
#include <stdint.h>
typedef struct {
    int64_t epoch, frequency, slot;
    int rate;
} PcNativeClock;
static int64_t pc_native_clock_due(const PcNativeClock *c)
{
    return c->epoch + c->slot * c->frequency / c->rate;
}
static void pc_native_clock_reset(PcNativeClock *c, int64_t now, int64_t frequency, int rate)
{
    c->epoch = now; c->frequency = frequency; c->rate = rate; c->slot = 1;
}
static void pc_native_clock_catch_up(PcNativeClock *c, int64_t now)
{
    if (now > pc_native_clock_due(c)) {
        int64_t slot = (now - c->epoch) * c->rate / c->frequency;
        if (c->epoch + slot * c->frequency / c->rate < now) slot++;
        if (slot > c->slot) c->slot = slot;
    }
}
/* With VSync a target at or just above the display's rate slowly fills the
 * swap chain. It then stays full, so every frame waits two or three refreshes
 * before it is seen. A blocked present reveals that. Run two percent slower
 * for fifty frames: exactly one queued frame drains, no frame is dropped and
 * no step is visibly longer. Back off when the display is simply slower. */
typedef struct PcNativeQueue { int blocked, draining, rest, pause; } PcNativeQueue;
static void pc_native_clock_drain(PcNativeClock *c, PcNativeQueue *q, int vsync, uint64_t blocked_ns)
{
    if (!vsync || c->rate <= 0) { q->blocked = q->draining = q->rest = q->pause = 0; return; }
    if (q->draining) {
        c->epoch += c->frequency / c->rate / 50;
        if (!--q->draining) q->rest = 24;
        return;
    }
    if (q->rest) { q->rest--; return; }
    if (blocked_ns < 1000000u) {
        q->blocked = 0;
        if (q->pause && !--q->pause) q->pause = 0;
        return;
    }
    if (++q->blocked < 4) return;
    q->blocked = 0;
    if (q->pause > 3) { q->rest = 1440; q->pause = 0; return; }
    q->pause++;
    q->draining = 50;
}
#endif
