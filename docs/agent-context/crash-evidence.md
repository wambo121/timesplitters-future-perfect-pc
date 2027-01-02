# Crash evidence extension
The Windows helper now uses `pc_guest_capture.h` to write bounded `TSFPGST1`
guest-memory records. Each record stores kind, guest address, requested length
and captured length; zero captured length means unavailable, never zero-filled
successful memory. Default capture includes register pages, the guest stack and
a candidate EDI model tree. Candidate data does not establish a root cause.
`TSFP_CRASH_EXTENDED=1` expands register regions while retaining a 1 MiB file cap.
Windows shared packet schema is 5. The fatal thread still only publishes its
register packet; remote memory reads happen in the separate helper.
`tests/diagnostics/test_guest_capture.py` checks bounds, missing regions and both
modes. The Darwin helper uses the same bounded writer with `mach_vm_read_overwrite`;
process-access denial is recorded explicitly without requesting elevated access.
Native execution remains unverified here. Separate `model-history.txt` records
recent model addresses, node indices and recursion depth via the shared wrapper
at US guest 0x583E0, without crowding out gameplay breadcrumbs. These records do
not establish allocation/free history; backing-block lifetime tracking is described below.

## Backing allocations and match context

`2150-allocation-history.patch` installs a startup-only observer before device
workers exist. `guest_allocation.c` invokes the optional observer under its
existing lock, after successful allocation/release. The callback must never
allocate, block, or reenter the allocator. Events preserve kind (1 heap,
2 reservation, 3 physical), address and byte count; bit 8 denotes release.
`allocation-history.txt` has its own bounded ring, exported by both helpers and
launcher ZIPs. It records backing blocks, not the game's internal model-pool
suballocations; do not infer a specific model's death solely from this history.

The existing safe guest sampler additionally records changes in humans, bots,
difficulty and capacity. Names/paths/user profile text are not added. This is a
bounded sampled history, not a guarantee of every transient gameplay event or
30 seconds of coverage.

The patch loader places the allocation observer after the independent allocator
and final boot changes. Stopping the allocator discards its ownership state;
that shutdown does not synthesize individual release records. This history is
best-effort crash evidence, not a complete heap accounting ledger.

The co-op launcher edition (`STORY_COOP_EDITION`) starts the game with
`TSFP_STORY_TRACE=1`, so a guest's ordinary `Logs/*.err` holds the co-op events.
Nothing is uploaded. Test: `launcher_story_coop.cs`.

## Co-op play recordings

`TSFP_STORY_RECORD=1` makes `pc_story_record.inc` add one `[PC-STORY-REC]` line to
the session log every 250 ms of online Story, cutscenes included: UTC milliseconds,
role, mission tick, reload epoch, scene, state, flags, section, zone mask,
checkpoint mask and per player `x,y,z,yaw,pitch,health,weapon,state`.
`tools/network/story_record_compare.py HOST GUEST` estimates the clock offset of
the two computers from the players' movement and lists differences that last.
It is a diary, not an input replay.

Only the co-op launcher edition offers it (`RecordingsPage.cs`, Tools & Logs). It is
off until the player picks a folder, for example one shared through OneDrive; the
launcher holds no account data. After a match `PlayRecordings.Sync` copies an
allowlist of co-op and FPS lines, masks addresses and drops lines with paths.
Invitations, saves and crash dumps stay local, as do matches played before the
choice. A folder that was unavailable is caught up after the next match.

## Co-op problem reports

F8 in an online Story match, or `Report a problem` in the sidebar's Logs group, files a
report. `src/diagnostics/pc_report.c` owns keys, picker, limits and one writer thread;
`pc_story_report.inc` supplies values and shares number and category with the partner,
never pictures or values. Each machine writes `TSFP_REPORT_DIR/<time>-<id>/`:
`screen.bmp` (at most 1280x720 pixels in area) and `report.txt` with values, 30 s of
`[PC-STORY-REC]` lines before and 10 s after. Equal ids belong together. A `.part`
folder never finished: the game closed within 10 s, category and values are still there. `image=unavailable` means no frame was presented for 2 s or
the readback failed; `readback_ms` is what the picture cost the render thread.
Full-screen movies skip the level update, so the movie clock(98E50) runs the
report frame there.
Without
the variable, or outside online Story, F8 does nothing here. The match value leaves out
the reload epoch, so reports cross checkpoint restarts. With three or four players the
host does not pass a guest's report on. Patch 3190 registers the capture before present.
The co-op launcher sets the folder to `Logs/reports`; `PlayRecordings.SyncReports` copies
reports made since the recordings folder was chosen, as PNG and filtered lines.

## Disc screen evidence

The title shows "problem with the disc" from `000235E0`; that routine never
returns. The stream reader at `00028D50` calls it when `ReadFile` pends but the
thread's last-error word is not 997 (return address `00028F86`), or when
`GetOverlappedResult` fails (`00028FB4`). `pc_story_disc.inc` (patch 3164)
remembers the last 32 writes through `SetLastError` (`0037E9CF`) and prints them
as `[PC-STORY-DISC]` before the screen appears.

At the first check only, and only if the OVERLAPPED already reports success with
data, the wrapper returns so the title's own second check decides. This contains
a rare co-op guest dropout seen once on return to the lobby. The writer of the
wrong value is unknown; a `data arrived; continuing` line is new evidence, not
proof of a fix.
