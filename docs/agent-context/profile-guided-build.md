# Profile-guided Release build (Windows/MSVC)

`tsfp.ps1 Build` uses `build/pgo/profile.pgd` when it exists (`-ProfileGuided Off`
ignores it) and prints `Profile-guided build: on|off`. The Release executable is
then compiled with `/GL` and linked with `/LTCG /USEPROFILE`. Without a profile the
build is the ordinary one. The profile is a private build product, never committed;
it is derived from running local game data.

`src/runtime/msvc_generated_code.cmake` owns the policy (`TSFP_PROFILE_MODE`):
`recomp_context_*.c` and every unit with a compiler exception keep `/GL-`, because
the whole-program back end crashes (C1001) on continuation units. CMake caches the
flags, so `tsfp.ps1` always passes both states explicitly.

The linker writes to its own copy in `build/windows`; the recorded file stays
unchanged. It survives source edits: changed functions only lose their counts.
Re-record after a large regeneration of the lifted code.

## Register loads

Whole-register loads (MOVSS/MOVSD/MOVD/MOVQ/MOVUPS from memory) are emitted by
`translation_sse.py` through `RECOMP_XMM_SET32/64/128` in `recomp_types.h`
(Patch3157). Every lane is still read once and in order, but the register is
replaced by one 16-byte store. Separate lane stores followed by a full read stall
on store forwarding: the matrix product US153270 fell from 144 to 27 ns and the
quaternion blend US150960 from 161 to 43 ns with identical results. Scalar
conversions write a full result for the same reason. Keep partial lane stores to
the guest registers out of new emitters.

## Recording again

1. Configure a second build directory like `build/windows`, with `/GL` in both
   Release flags and `-DTSFP_PROFILE_MODE=Record`; copy the generated network
   identity files, then build. Put `pgort140.dll` next to the executable.
2. Play varied scenes with a disposable test profile. The instrumented game is
   several times slower. Use `pgosweep /reset <exe> <name>.pgc` after each scene and
   discard the menu/loading counts first with `/onlyzero`.
3. `pgomgr /merge *.pgc profile.pgd`, then copy the result to `build/pgo`.

Measure with `--profile-presents --no-captures` at a target above the display rate;
developer log lines and screenshots distort the numbers.

Tests: `tests/compiler/test_msvc_generated_code.py`.
