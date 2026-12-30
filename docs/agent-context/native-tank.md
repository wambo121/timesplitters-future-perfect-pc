# Mission 2 tank above 60 FPS

US255550 gates movement on whole ticks but scales turret turning by the float
delta, so native rates turned the turret at a fraction of its speed.
`src/gameplay/pc_native_tank.h` runs the original on tick frames with the whole
tick delta and shows a pose eased between the last two ticks. The true pose is
restored before every update; external changes, destruction (state 10) and jumps
win. `pc_story_network_tank_update` applies it to solo, host and guest routes.

Test: `native_tank.c` in `test_native_timing.py`.
