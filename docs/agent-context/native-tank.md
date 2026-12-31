# Mission 2 tank above 60 FPS

US255550 gates movement on whole ticks but scales turret turning by the float
delta, so native rates turned the turret at a fraction of its speed.
`src/gameplay/pc_native_tank.h` runs the original on tick frames with the whole
tick delta and shows a pose eased between the last two ticks. The true pose is
restored before every update; external changes, destruction (state 10) and jumps
win. `pc_story_network_tank_update` applies it to solo, host and guest routes.

Test: `native_tank.c` in `test_native_timing.py`.

## Other whole-tick movers

US20D810 poses from its old tick count and advances afterwards, so its pose is
settled by a second pass with zero ticks in the same call.
Patch3156 routes US18DF30 (mission 10 flyers, tags PN04/PN05) and US20D810
(mission 8 swinging scenery, tag SLVE) through `pc_native_object_motion.h`, which
applies the same rule per object: whole tick duration, pose eased between ticks,
true pose restored first. Test: `native_object_motion.c`. When surveying for more,
use the median interval between position changes: a rate per second also flags
characters that merely walk part of the time.

Both features live in the `_WIN32` part of `pc_story_tank.inc`; other hosts call the
original directly. Fixtures that include it (`fov_settings.c`, `story_lobby.c`) need a
`sub_0020D810_gen` stub. To hit the tank in a probe, write mode16 (projectile8, ammo19)
into the right-hand record at actor+1D4 (+30 mode, +38 clip) and hold key1.
