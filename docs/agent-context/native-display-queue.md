# Display queue pacing with V-Sync

Patch3155 publishes `g_rhi_queue_wait_ns`: time a V-Sync frame waited in Vulkan
acquire/present for the display, never the GPU fence. `pc_native_clock_drain`
reads it and paces 2% slower for 50 frames after four blocked frames, which
drains a queued image; it backs off when the display is slower than the target.
Without V-Sync or a reporting backend the value is 0 and pacing is unchanged.

Tests: `native_queue_drain.c` in `test_native_timing.py`. Patch3155 is last in the
stack and only measures; the policy lives in `src/gameplay/pc_native_clock.h`.
