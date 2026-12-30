# Packed vertex conversion checks

`0600-vertex-expand-strides.patch` changes common HLE `hle_d3d8.c`. The parsed
declaration places converted attributes in a prefix before the unchanged
stream-zero tail. Attribute/width dispatch moves outside the vertex loop;
per-vertex attribute order remains, including overlapping prefix outputs.
Every draw reads fresh source bytes into a new zeroed allocation. No vertex
data, transformed pose or allocation survives that draw. Stream lookups and
their failure order, padding, SHORT/NORMPACKED3 arithmetic and width/format
fallbacks retain their existing behavior.

`0610-vertex-expand-tiles.patch` follows that patch and bounds every attribute/tail
pass to32 vertices, rather than sweeping a large expanded buffer repeatedly.
Advance to `begin + min(vertices - begin,32)` to keep the final partial tile
within range without unsigned wrap. All vertices are still converted. Compare
tiny, partial-tile and large draws; a96-vertex benchmark alone missed the initial
whole-buffer kernel's slowdown above16,000 vertices.

The selector tail-calls the unchanged generic fixed-function body or the packed
setup. A portable noinline compiler boundary preserves the generic compiler
scope; no OS rendering adapter or guest-clock change is added.

`tests/graphics/test_vertex_expand.py` compiles the full production functions against
`vertex_expand_reference.inc`, the frozen pre-change HLE body.48,000 layout comparisons
span vertex counts0..1024, four rounding modes, fresh/aliased streams, overlapping prefix outputs,
zero padding, lookup/allocation failure and source/destination guard pages.
Widened raw-copy, read-only extra-byte, wrong-stride, reversed-order and missing-
fallback plus repeated tile-origin mutations must compile and then fail. The extra-byte mutation preserves
output and must still fail at a guard page. Guard cases must reach conversion, rather
than accidentally passing because stream validation rejected their layout.
Protected cases use4/132/260 vertices and16 usable pages plus one guard page;
they span multiple tiles while keeping destination allocations16-byte aligned.
Another128 cases compare complete large outputs near4,096/16,384/65,536 vertices
in both packed layouts, using NORMPACKED3 and SHORT4 under all four rounding
modes. Keep these checks distinct from performance timings/checksums.
Both native CI hosts run the fixture. It needs no game assets.

The optional executable arguments `<scenario> <enabled>` time600,000 draws of
96 vertices for a32-byte packed layout, fixed-function layout or50-byte packed
layout (scenario0/1/2). Compare seven alternating method pairs and retain the
source/patch hashes. This is CPU-kernel evidence, not game FPS, complete renderer
fidelity or physical Mac acceptance. Live measurements belong in STATUS.

## Pushed-array gathering

`test_push_gather.py` compares complete production gathering against its frozen
original:24,000 calls, fresh bytes, mixed formats/strides/offsets, holes/overlaps,
invalid declarations/readability and allocation failure. Guard pages bound source
and destination for sizes1..64. Additional16,384/65,536-vertex draws exercise
large buffers;1,536 direct-helper cases check zero/reversed/wrapped32-bit source
strides and first indices against the original expression. The pointer stub
widens the already-evaluated expression like production, so it cannot hide an
incorrect widened source accumulator. Over-read/wrong-stride/wide-source
mutations must compile and fail. Both native CI hosts run it.

`0570-strided-vertex-increment.patch` advances the guest offset modulo2^32 and
the destination offset at `size_t` width. It keeps fresh `HLE_PTR` resolution,
copy order/widths and the unusual-size fallback. Its optional six-pair benchmark
uses2million96-vertex draws per round, alternating methods. Component timings
are separate from game FPS; renderer captures occur after this gathering stage
and cannot independently test it by replaying unchanged post-conversion inputs.

## Controls fixture clock

The Windows `tests/input/pc_controls.c` expiry check uses GetTickCount64, matching the
adapter's clock. Sleep(40) can advance that coarse clock only31ms, short of the
34ms Reload pulse. Wait for at least40 tick-clock milliseconds before asserting
expiry. Optional `TSFP_TEST_RELOAD_PHASE_MS` (0..20) shifts the test poll and
prints elapsed/button diagnostics. Preserve the expiry and held-Fire assertions;
no production Reload/Fire policy changes are needed for this fixture failure.

## Per-draw memory and used vertices (patch3152)

`src/graphics/draw_scratch.h` gives each per-draw purpose a thread-local slot that is
reused instead of calloc/malloc/free. Never free a slot or keep it past the draw;
ask with `clear` when holes must read zero. `test_draw_scratch.py` owns the contract.

`src/graphics/index_compact.h` lists the vertices an indexed pushed-array draw uses
when its index range is wider than its index count, and renumbers the indices. The
gather then copies only listed vertices, in ascending order. Triangle order and
vertex contents are unchanged; the draw's other streams are not read on this path.
Guest indices are read once into the output, and a range change falls back to the
whole-range draw, as does a missing slot. `test_zero_base_indices.py` compares this
with the frozen driver and `test_push_gather.py` compares listed rows.

## Descriptor path (patch3153)

Intel's Windows Vulkan driver copies every pushed descriptor set into a finite heap
and waits for the GPU when a frame exhausts it. `rhi_vulkan.c` therefore uses the
existing descriptor pools when the Windows adapter's vendor is 0x8086. Other vendors
and hosts are unchanged. `RECOMP_VK_PUSH_DESCRIPTORS=1/0` forces either path.
Pushing only changed bindings was tried and rejected: the driver lost the device.

## Scene-load cache work (patch3154)

A new scene needs several shaders and pipelines at once, on the drawing thread.
`rhi_shader_cache_get` no longer creates the cache directories: only
`rhi_shader_cache_put` and `rhi_cache_file_path` do. It reads the saved preference
once per lookup, so toggling and clearing still act at once. `find_pipeline` starts
the periodic `pcache_save` through `src/graphics/background_job.h`: one worker slot,
skipped while busy, joined in shutdown before the final save and before the Vulkan
cache is destroyed. The worker reads only `V.dev`/`V.pcache` and the disk path.
Tests: `test_shader_cache.py`, `test_background_job.py`.
