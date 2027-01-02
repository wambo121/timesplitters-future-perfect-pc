# Shared Online Story campaign lifecycle

The user confirmed on 2026-11-09 that Time to Split is playable from start to
finish with two, three and four players. This is human acceptance of mission
one, not agent verification of the remaining campaign.

The shared lifecycle and host pause-menu changes were committed as4d00f4e0
and integrated into online-story-coop on2026-11-09. Continue Story work there;
the temporary lifecycle branch is no longer the active development branch.

`pc_story_load.inc` includes `pc_story_campaign.inc` before the shared adapters.
It owns campaign eligibility and the original US mission-table scene lookup:
13 records at4D1AC0/stride44h, gameplay scene at+6, intro/outro at+20h/+24h.
The lifecycle stays within typed Online Story, enabled networking, gameplay
stage1, original gameplay flags80008, and active phase15. Checkpoints, restart,
cameras, objectives, dialogue, world objects, effects and drops use that common
scope. Intro/outro movies and rewards retain their separate transition paths.
Arcade, System Link and Local Story retain their original paths.

## Loading, completion and ownership

Objective notices in `pc_story_objectives.inc` track the first applied host
snapshot separately from the guest record's existing values. Setup can already
load an active objective; equality is not evidence that its banner was shown.
Cache identity/kind/flags/state, not the periodically refreshed packet serial.
A checkpoint reload keeps the banners already seen (`story_objectives_reload`); a
mission load forgets them. An objective taken back by a retry is announced again.
Keep notifications pending through suspended control and the global cinematic
flag7DE45C bit02000000. A delayed queue entry can be erased by intro setup:
acknowledge delivery only once its elapsed timer at+144 is nonnegative outside
the cinematic; retry a discarded entry after control returns. For a matching first
snapshot, retain an existing native kind6 queue entry referencing that record;
otherwise call original227430 once when the owned context is ready. Actual
status changes still request their normal notice. No VM callbacks are replayed.
Original227430 maps context+4 to the local HUD, and148DC0 queues its kind6 entry
in7A6160 + local_port*177Ch, sixteen slots of16Ch at+38h, record pointer+164h.
Online P2/P3/P4 own local HUD0; never use their global actor slot as a HUD index.
The original-US fixture executes both routines for each guest slot in parties
2/3/4, covering first matching state, later transitions, deferred control,
refresh/retry deduplication and native-already-queued notices. Existing runtime
CI includes it through `test_quit_menu.py`. The current-menu four-player
Scotland `--objective-probe` observes queue identity and the visible phase,
then retains per-peer `objective-visible.png` for actual banner review.

Story Coop Developer Tools use host-owned speed/audio/god/ammo values over
the reliable class1E channel (`pc_story_tools.inc`). Guests retain only local
camera/movement controls. Host checkpoint advance uses native capture followed
by the synchronized restart, flushing capture before reload; it never sends
bookmark pointers or snapshots. See [Tools policy](developer-tools-integration.md).

`pc_story_network_prepare` preserves the joined ownership header through every
intro, ending, reward page and next-mission GO. Late-join bootstrap applies to
any recognized gameplay mission. `pc_story_network_stage_builder` uses the
selected mission's real gameplay scene for original65940's eligibility checks.
Missions without an ending movie must enter rewards from gameplay directly:
pretending scene106 is already open makes the original builder advance too
early. Guest completion recording accepts a direct gameplay-to-rewards message
only when that mission has no ending movie. It temporarily restores the selected
mission/difficulty globals for original668F0 and preserves the prior values.

Mission13 has no successor. Original65940 then builds the offline credits scene56,
which is no Story config: the host reached Game Over there and the guest was
disconnected. `pc_story_network_campaign_end` runs before original2D38C0 (the
rewards GO, via `pc_network_bots_guest_start`) and before the65C70 route, and uses
the retained-lobby leave instead. The guest accepts the same reliable return from
its reward page. While leaving scene106 the stage builder sets7DE458 bit00800000
for that one call; otherwise original65940 replays the ending movie. The offline
credits are therefore not shown in Online Story.

Original ready exchange, reliable generations, reload epochs and match identity
remain unchanged. No pointers or entity handles cross the wire; see Host-owned progress.
Checkpoint capture/restore extends native two-player bookmarks to slots2/3;
host-only full-level/checkpoint reload, Game Over, leave, departure and rejoin
rules apply throughout the campaign. Guest rewards precede the waiting page.
Vehicle seats bookmark weapon0. Restore then selects the weapon each player last
held on foot (`story_checkpoint_hand`), if the restored inventory still owns it.

## Authored starts and cameras

Remote human aim initialization lives in `pc_story_aim.inc`, after the original
frame and cinematic update. Native DA2A0 resets actor+BC0 (cached muzzle world Y)
to zero. Story D19F0 approaches native BB8 by .01 per update; remote25A7F0 uses
BC0 at25B30F while the owned view uses BB8 at25AE4F. At Scotland's negative
world height this made remote models aim upward for many seconds despite zero
look pitch. Seed BC0 from native BB8 once the new remote body's arm layer is
ready, adjust the current B8C aim point by that height difference, and reset
actor+B94/model+C0 to native -999 filter sentinels. Native57880/57550 then acquire
the actual target without easing from spawn. Ordinary subsequent smoothing,
look, native animation timing and all owned views remain original.
A guest can become active before its first cinematic packet, at a constructor
origin; clear initialization history during cinematics and acquire the final
post-warp muzzle when control returns. Do not retain an early seed across the
authored intro. A skipped intro may never become active on a guest: track body
world Y and reacquire after a vertical discontinuity greater than4 units in one
observation, including the first owner movement packet placing that replica.
Normal smaller changes retain native smoothing. Initialization binds body/model/spawn/match/reload epoch/scene, including reused
checkpoint addresses; canonical human links and cinematic/freeze guards apply.
The original-US fixture executes D19F0 across13 scenes,2/3/4 humans and every
owned slot, including reused-body reload epochs and preserving later easing.
The current-menu Scotland `--aim-pose-probe --fire-probe --restart-probe` retains
early/later arm-controller and muzzle-height captures on load and level restart.
Add --aim-checkpoint-probe to enable Tools only in the disposable host controls
copy and invoke its native checkpoint capture/reload through F1/search/button.
Aim assertions cover only enabled native arm overlays (D0 bit1 clear), with at
least one active remote layer per view. Keep disabled full-body/cinematic poses
original; verify initialization when the arm layer becomes enabled. STATUS
records exact native checkpoint-load and reviewed pose acceptance.

Guest health HUD recovery lives in `pc_story_hud.inc`, called from the shared
Story frame adapter. Original14D3A0 draws body+268's component while its float
at+140 is positive. Original13A2C0 ages that timer and40 segment flash clocks,
updates20 health/armor threshold states and starts a two-second display when
they change. It never changes health. A7870's only13A2C0 call is in its first
entity-list pass (head7B4CC0, next+0), gated by body+78==0; the other pass omits
HUD aging. Do not force the bar hidden or subtract damage again to repair it.
The adapter supplements this original update only for a validated locally owned
guest human missing that native path. It scans the bounded update list once,
skips bodies already eligible there, fails closed on invalid/cyclic lists, and
deduplicates by guest frame/match/reload epoch/scene. The guest-frame counter
7497B8 keeps fractional beta-rate updates distinct within one60-Hz tick. Reciprocal human
context/body/actor links, active state and existing Story/cinematic/freeze
guards apply. Host, NPCs, Local Story and Arcade retain native behavior.
The original-US HUD fixture covers all13 scenes,2/3/4 humans, expiry and later
damage, native-list suppression, duplicate/fractional frames and invalid/paused scopes.
`story_pair_game.py --mission 1 --health-fade-probe --skip-intro` uses ordinary
host pistol input and read-only guest health/HUD captures through current Online
menus. Require damage to show the HUD, stable health through a four-second wait,
and an expired timer; inspect hit/expired PNGs. Saves/settings remain isolated.
Recycle obsolete command PNGs before a new pass: retained captures from earlier
tests count toward the runner's48-image limit. Keep selected before/after proof.

Human animation recovery in `story_human_pose_frame` is conditional on actual
model-clock progress. The earlier Scotland investigation found missing callbacks
and frozen clocks, but callback absence alone does not prove that a model is
stalled. A mission-one host/guest trace showed native rendering advancing the
clock by1/60 second and the old fallback adding another1/60 each update.
The adapter now compares primary/next clip times, clip identities and loop cycle
with its last completed observation, including any fallback advance. Native
progress resets the stall count; a single held update is allowed. Only two
successive unchanged observations enable one5FEB0 advance per update. This
preserves native30Hz held frames and recovers continuously frozen models after
a short observation window. No playback speed, clip selection or callback is
changed. The original5FDC0 freeze/cinematic path remains authoritative.
Ladders(context state200) skip the held window: 258CE0 starts the climb clip at
time zero and25E400/25DD70 steps off in the next update while that time is still
zero. Recovery therefore advances in the update that starts the climb and on
each unchanged one. Without it both players bounced on and off every ladder in
Online Story(mission4 blocked, host camera left in chase profile4/5), while
single player climbed it. The lobby CPU matrix covers the transition.
Clock history is local per human and bound to body/model, match, reload epoch
and scene. Invalid/frozen/scripted contexts clear their history; global
cinematic/pause/non-Story exclusions clear all history. Restart/rejoin or a
replaced model must establish fresh observations. Bounded optional
`TSFP_STORY_TRACE` records previous/observed/post-fallback clock values and
whether recovery ran (at most16 rows per slot/process).
The campaign CPU matrix covers all13 missions,2/3/4 humans and both roles:
clock progress, intermittent held updates, sustained stalls and continued
recovery, next-channel progress, loop changes, reload/model identity, authored
callbacks and frozen/cinematic exclusions. The original-US contract verifies
the advancing wrapper and freeze gate. STATUS records live timing evidence
separately from full mission acceptance.

Online roles are fixed by `story_player_character` in `pc_story_lobby.inc`:
slot0 is Cortez12, slot1 is this mission's original Splitscreen sidekick from
mission-table row+Eh, slot2 is selectable Private Hicks104, and slot3 is
Private Jones103. First-mission P2 is the original Story Hicks75. Lobby,
validated host/guest launch configs, restart and next-mission preparation all
apply the same mapping while retaining joined ownership and other config data.
P1 remains Cortez12 even where the original final mission selected variant116.

Story's native friendly predicate D6F00 ignores actor team numbers in mode10.
It tests bit8000 in the character definition selected by actor+48 (table53C508,
stride20). Cortez and the authored sidekick carry that bit; selectable Private
Hicks/Jones do not. Shared team1 therefore did not prevent the reticle's D00F0
predicate from treating extra humans as hostile. Do not alter global character
flags: an NPC can use the same definition and must retain authored behavior.
Additive patch3060 wraps D6F00 through `pc_story_network_friendly`. It returns
friendly only for two validated human contexts in typed Online Story: canonical
context/actor slots, active party bounds, reciprocal body/actor/context links
and the existing Story team scope must all match. All other arguments/modes
use the original predicate. No model metadata, target selection, damage rules
or color tables are rewritten. Original D00F0 then suppresses its hostile
reticle indication naturally. Native Story transport remains under MAC-013.
The original-US targeting fixture executes actual D6F00 and D00F0 code: it
first reproduces hostile extras, then covers every human pair across13 missions,
2/3/4 humans and both peer roles, preserving friendly/hostile NPCs (including an
NPC with Private Hicks's definition), incomplete links, Local Story and Arcade
team rules. Existing runtime CI runs this through `test_quit_menu.py`.
The four-player runner's `--friendly-probe` uses ordinary mouse input to aim
owned P1/P2 views at P3/P4, captures the native F84 target and checks bounded
D011C reticle-caller traces. It restores the original look before movement.

`pc_story_network_frame` places every owned human once per load, even when its
constructor body already reads active state2 at the world origin; see the startup
adapter notes in [systems details](systems-details.md).
`pc_story_network_spawn_pad` asks original CF060 for local slot0 for P1 and
local slot1 for every other online player. The temporary slot, cached-pad and
random-map selector changes are restored before returning; player ownership,
body creation, native authored starts and checkpoint lookup remain engine-owned.
This replaces the former mission-one placement of all peers beside Cortez and
the primary-pad fallback for extra players. P2 keeps that native start. P3/P4
use private tokens7F02/7F03 and copy its32-byte record, offsetting world X by
-1.25/+1.25 metres and world Z by+2 metres. This leaves the mission-one
Hicks approach clear. Height, heading and metadata stay authored.
Private rejoin tokens7F01..7F03 retain P2 pad metadata and the host's validated
numeric rejoin pose; record/tag/index hooks never index ordinary pad tables with
a private token. Local Story, Arcade and movies use their original paths.

All players retain the first mission's native type27 hanging camera intro,
including secondary humans (user correction2026-11-23). No upright secondary
view composition, initial-look rewrite or opening viewmodel omission is applied.
Native camera updates, rendering, animation callbacks and pistol handoff remain
on their original paths. Spawn spacing above is independent of camera position.
The bounded runner accepts `--presentation-probe --opening-view-probe --skip-intro`
for mission0. Fresh early capture sidecars record camera type, animation time,
eye/forward/up/target and human positions. The probe requires all four owned
views to retain type27, advancing animation and inverted up vectors; later
movement, firing and restart probes verify the handoff into ordinary gameplay.
Movement inputs run in actual human-slot order. The role/start probe checks
separated adjacent guest positions and native P1/P2 source selection.
The handoff ammo probe compares pre-movement snapshots; later native Story
grants/pickups may legitimately change one owner's ammunition. Firing consumes
from each owner's post-movement ammo baseline.
The bounded spawn trace reserves six observations per actual slot so repeated
lookups for one human cannot consume another human's evidence.

Camera tags, fades, inset views, active cue lifetime and rally positions use the
shared numeric snapshot path. A fresh later mission must not wait for Time to
Split's pistol handoff: `opening` is specific to mission one. Later missions
lock input for the active authored camera and release it at its end.
Script action23701A also plays recorded camera tracks (CB3E0, mode27) without a
cue or cutscene flag200; the mission6 boss introduction lasts about18s. Native
split screen shows both players that picture. `story_cine_shot_publish` sends the
track number, option bits01B00000 and a restart serial; the guest starts its own
copy once and never restarts a finished one. Unknown track numbers are ignored.
HUD14CC80 draws authored boss, escort and object bars from the single entity
pointer context+FF4, which mission scripts set in the host's view only.
`story_cine_meter_publish` sends the entity as an actor slot or shared world key
plus displayed values; the guest resolves its own copy and its native HUD draws
the bar. Type20000 belongs to each player's own aim and is not shared. Models595
and596 take their name from the tag at actor+BF0 descriptor+28 and draw nothing
without it. Guest allies can lack that descriptor, so `pc_story_network_meter_draw`
(patch3110, wraps14CC80) lends a zeroed one with the host's tag during the draw only.
For a host camera begin triggered by a remote human without a local view,
`story_cine_script` runs native D4B00 on the host's actual camera owner. The
triggering human remains the rally anchor and enters native suspended state256;
only the camera owner retains update/end callbacks. Explicit ends for that
anchor route to the owner, while native C8640 completion finds the same real
view and D4BE0 restores all humans. Reset clears the owner. This prevents
Local Story CB110 from hiding the host's only view while no host camera can
advance the scene, as observed at Scotland's guest-operated portcullis lever.
Existing valid local views and non-Online Story paths retain native behavior.
Scotland's later25C525/25C555 warp can also displace the host camera owner.
The host frame restores a displaced active cue through the scoped native begin,
retaining its update/end callbacks, cue serial and scene anchor. Intact cameras
are not restarted. A remote rally anchor retains its exact own feet; applying
the ordinary guest staging offset to itself creates position feedback as its
owned pose returns to the host. Other humans still stage adjacent to the anchor.
`test_story_original_camera_owner` executes supported US D4B00/CB110/C8640/
D4BE0 for every triggering role in parties of2/3/4, including native completion,
explicit end, callback ownership and restored control. Its reverted-owner
mutation must reproduce the failed host view. It uses the existing menu CI route.
The original-camera fixture includes a scripted displacement before completion;
the campaign fixture feeds each remote anchor's staged pose back for60 updates
and requires stable feet and rally serial.
The live lever route is `story_pair_game.py --load-probe --lobby-controls
--mission 1 --difficulty 1 --players 2 --portcullis-probe --skip-intro`.
Both disposable controls copies enable Tools and bind N to no-clip through
the bounded runner's `--bind-test-flight` option (the default is unbound).
Host native checkpoint advance
and God mode provide setup; guest native no-clip flight reaches the recorded
lever platform and is disabled before the ordinary E interaction. The probe
requires visible type17 cameras on both peers, native completion/control return,
and host movement through the raised portcullis. Do not describe flight setup
as a validated staircase walking route. The bounded runner samples the first
1200 gameplay ticks at100ms and later gameplay at500ms to keep long probes
within its2400-sample/600-second limits; command captures remain immediate.
For later missions, the owned actor's valid inventory selection is saved at
the active-camera boundary and reselected through the original API after the
camera ends and state2 returns. This prevents a cinematic's older unarmed view
from replacing a recently delivered firearm, without awarding inventory/ammo.
The save is bound to that context/actor and consumed once; reset invalidates it.
The first mission's sniper preparation guard, ammo/grant callsites and broken barricade
mesh remain scoped to their authored content. Do not copy those scripts, weapon
IDs or mesh IDs into other missions. The previously deferred extra sniper freeze
still needs human retesting; generalization is not proof of its resolution.

## Authored inventory grants

The first three-player Scotland probe reached scene4, released all cameras and
passed owned movement, but both guests retained fists (view weapon37) while
the host received its firearm. Bounded tracing identified native script grant
callerC0407 awarding raw weapons56 and5 to the primary human. Later missions
relay only this authored primary-human grant; ordinary pickups and NPC grants
stay individual. Its preceding native ammo callsC03A5/C03BD carry exact primary
and secondary ammo quantities. A grant alone left guests with empty firearms;
the relay now retains these quantities and uses the original ammo-pickup API
before the original inventory grant/select calls. Scotland requests80 pistol
rounds; the native cap produces60 total (eight loaded/52 reserve). Keep the
native cap rather than interpreting the request as a magazine count.

C0407 turned out to be the grant inside every pickup (C0310 via C1360), so the
host's ordinary pickups reached every guest as well: two players then carried
one TNT. `story_loadout_authored` relays only the start weapons, which lie on
the start pads and are taken in the first ticks (60 at most), and items handed
over by script (C1360 called from20ECD3). The Temporal Uplink (56) lies on
Cortez's pad alone and is never relayed, also not to a late joiner.
The mission-one pistol/rifle ammo pairs and animation callback suppression
retain their original content scope.

Loadout records use version3 magicSLD3 and a44-byte layout, adding two bounded
ammo-kind/quantity pairs to the legacy fields. Values are numeric, with no
pointers; legacy mission-one records require zero exact-ammo quantities.
Per-weapon replay slots and selected-scene match validation retain both awards.
Later missions use equipped2 for a
carried item without changing selection; equipped1 selects a newly awarded
firearm. Existing inventory never refills or overrides the user's selection.
If the grant arrives before the host's equip action, remember the guest's
selection and finish that transition once, only if the guest has not switched
weapons meanwhile. The later equip snapshot must not award ammo again.
The gameplay content identity separates these builds from older previews.
The campaign fixture executes these grants with every later scene and party
size, each guest ownership slot, reordered carried/firearm messages, grant-before-
equip delivery, intervening guest selection, rejected ammo bounds and repeat
delivery. Live firing and restart acceptance is recorded separately in STATUS.

## Returning players

`pc_story_network_admit` (patch3150, wrapper of slot search355FE0) retires silent
machines before host join handler2EE79 picks a slot. A reload resets every native
last-heard tick774488 to-1, so `story_peer_clocks` keeps its own silence clock.
Outside gameplay flags a departure is a campaign death: the newcomer is refused.
Native silence timeout355AF0 runs only in game states4..7. The host lobby waits
for20 unanswered resends (about85 seconds), even when the companion left cleanly.
A closed game that returned sooner became a third player beside its ghost, so
phase11 at scene101 retires peers silent for ten seconds on the same join.

Private rejoin starts7F01..7F03 clear pad flag800. With it, original2B05A0 slides
the start from the pad toward a linked authored pad; from the host's pose that
ended beside the Scotland map, the guest fell35 metres and both saw Game Over.

`pc_story_kit.inc` returns a player's own weapons and total rounds. Guests report
changes at most every30 ticks; the host keeps the last report per name and slot,
plus the state at the newest checkpoint. Reports are ignored while a restore is
unanswered, because they only show the empty hands. A checkpoint reload rolls
back to the checkpoint state and repeats the restore for players who returned
after that capture; a whole-level reload or new mission forgets everything.
Only players without a stored inventory start with the host's carried weapons
(`story_loadout_rejoined`), for their slot alone.

Bodies are built with the level only. A host starting alone therefore serializes
two humans with a vacant second seat, the state a departed guest leaves. With one
context a later joiner had no body and a black screen, even after a reload.

Only the guest lobby page4E99D4 polls the host's start (1CC4EF ->356990).
`story_lobby_start_frame` (pc_story_tools.inc) opens loading page5236DC when phase
is10 for60 frames while a submenu is open. History7BA264 lists the pages below;
the open page is child(+170)+4. Reward pages have no lobby below and stay native.

Scene cameras belong to slot0 and never draw that player's own body. On a guest
the camera belongs to another slot, so `story_cine_leader` clears entity+28 bit0
of slot0 every scene frame (packets set it about20 times a second) and restores
it once afterwards. Without it a second Cortez stood in the Scotland door scene.

## Regression and live routes

The Windows bounded runner's read-only `world_probe` includes active type64
pickup entities: native weapon/type, runtime ID and all matching pool entries,
position/bounds, update owner/callback, native pad, item phase/state/flags,
source and per-player cooldowns. Human snapshots also expose inventory state;
network snapshots expose replay/incoming markers. These observations do not
grant inventory, invoke pickup logic or change checkpoint state. Compare a
settled post-reload capture with the actual owned body before driving movement;
the guest can briefly be at its constructor origin before the host pose arrives.

Scotland's post-checkpoint K-SMG failure (2026-11-30) concerns NPC-dropped
weapon48. The manual demonstration retained matching runtimeID457 on both peers:
the guest touched the landed gun without receiving it; the host then collected
it. Original34FF30 removes pickup callback3/C1850 and installs physics
callback6/34E260. Native34E260's landing branch removes callback6, restores
callback3, then removes the body. `pc_story_drops.inc` now restores that callback
pair when the host reports a landed drop; removing only its rigid body stranded
pickup detection. Native requests, host grants and the accepted-picker field
remain authoritative. The drop-state fixture covers landing and recovery; the
original constructor fixture models native callback registration. Observer fields
include pickup/physics callbacks, body handle and last picker.

Scotland's gate camera uses authored tagCRCM/type17. Original25C525/25C555
returns Local Story P2 to first person after a scripted warp; the local player
watches P1's shared scene. `pc_story_cinematic.inc` recovers an online guest's
displaced first-person view while the same host cue remains active. Intact
cameras retain their playback position; explicit host end still wins. The lobby
fixture reproduces that reset with an unchanged cue serial. The current-Online
route is `story_pair_game.py --load-probe --lobby-controls --mission 1
--difficulty 1 --scotland-checkpoint-probe --skip-intro`. Measured Windows
acceptance is in STATUS; fixture passes alone do not establish collection or
rendered cutscene parity.
The two-client route enables God mode only through the isolated host Tools UI,
then uses its native checkpoint advance. `scotland_checkpoint_game.py` follows
the demonstrated doorway/column path, targets the courtyard guard by position
(NPC slots recycle), waits for an unclaimed landed weapon48 with callbackC1850,
and requires guest48/49 with no host48. It never grants inventory or warps a body
through observation hooks. Gate captures require state256/type17 on both views;
native camera end and ordinary movement remain part of the same run.

The existing `test_quit_menu.py` Story lobby fixture includes
`story_campaign_lifecycle.inc`: all13 authored scene IDs times2/3/4 players.
It executes production checkpoint capture, extra bookmarks, ordered capture
plus restart reception, full-level reload, duplicate rejection, guest authority,
fresh camera state, guest reward recording/readiness and late-join preparation.
Original-code config tests seed all13 US records and movie metadata, then execute
the real65940 completion/ending/reward builder for every party size. Existing
mission-one and mutation checks remain active. These are controlled engine-boundary
tests; they do not prove authored checkpoint scripts, collision or full missions.

`Test-StoryCoop.ps1 -Players 2|3|4` opens isolated manual games.
Both this launcher and `story_pair_game.py` now use the current `online_private`
HTTPS directory/UDP relay implementation via `story_coop_local.LocalTestDirectory`.
Only the isolated service URL and certificate pin are overridden. Automated
inputs traverse Story > Online > Online > Matches Available > Start New Match >
Create Lobby (guests select the listed host). No `TSFP_ONLINE_TEST_COMMAND` or
removed `lobby_server` fixture is used by these Story routes. Captures retain
network-chooser, native-match-browser and native-create-options for review.
Role/start evidence resolves the owned slot from the active actor with local_port0;
guest admission can differ from process launch order. Reordered actor/ownership
fixtures reject missing or ambiguous owners before checking native start traces.
`Test-StoryCoop.ps1 -Seconds 15` bounds a launcher smoke run; manual play has no
limit by default. Directory certificates remain in isolated test storage.
The native menu's lobby wrapper must delegate to `story_lobby_lookup` before
its original/Arcade fallback. That preserves automatic guest readiness, authored
Options/Progress controls and Story party returns; bypassing it leaves GO blocked.
The production FOV/dispatcher fixture exercises this composition through the
public lookup for both host and guest, including one-time reliable Ready.
 The bounded runner
accepts three players too. Use `tests/network/story_pair_game.py --load-probe
--lobby-controls --mission 1 --difficulty 0 --players 3 --fire-probe --restart-probe --skip-intro`
for Scotland the Brave loading, owned movement/fire and coordinated level reload.
It waits for actual gameplay after later intros, compares the selected scene and
each player's original weapon/ammo on restart. The authored checkpoint walking
route remains specific to mission one; do not relabel it as campaign coverage.

The shared helpers require no new OS adapter. Existing native Story transport
remains unsupported (MAC-013); Windows fixtures do not establish Mac/Linux live
Story acceptance. Keep that capability gap distinct from shared policy coverage.

## Character/start parity validation (2026-11-21)

`test_story_original_splitscreen_spawns` executes the verified original US CF060
against two authored starts and checkpoint bookmarks, comparing online parties
of2/3/4 with its actual local P1/P2 results. Its all-primary mutation must fail.
`test_story_original_config_stages` compares P2 with the original65940 builder
for all13 missions. The campaign fixture checks host/guest config ownership and
roles; the start matrix checks all13 scenes and both peer roles. These remain
in the existing menu CI route. The bounded four-client first-mission runner
adds `--role-spawn-probe`, which checks config/model IDs and traced native starts;
read-only actor snapshots now include model kinds. Live results are in STATUS.

Patch3045 wraps original158BC0, the Story character dependency preload. After
its authored NPC cast is registered, `pc_story_network_player_assets` passes each
configured human model to the original D7780 dependency registration. This
includes body, hands and animation resources for Hicks/Jones, which are absent
from some missions' fixed cast. It runs only in typed Online Story gameplay
loading; movies, local play and other modes retain their original preload.
The native wrapper shares the adapter but its unsupported Story transport stays
inactive. Missing assets are not hidden with a filename-pointer guard.

The same patch wraps original62F50's exact generic-catalog request. Typed online
Story gameplay reads the original complete dictionary from the bounded P5CK
entry in `pak/arcade/l_100.pak`, through the existing translated game root. Its
918 generic rows match the ordinary Story base; original per-level/cinematic
tables still merge afterward. The extra human body/hand rows are otherwise
absent from the Story catalog. `pc_story_catalog.h` bounds the index/payload,
validates offsets and strings, and rejects compressed/malformed entries. The
replacement uses the original scene arena (3DFA0 tag1), preserving registers,
arguments and the ordinary fallback. No game archive is modified or extracted
to disk. The menu CI route tests the reader, guest adapter and original catalog.

Original62790 omits the shared character archive in Story. Before158BC0, the
adapter mounts `pak/chr.pak` through original622D0(path,0,1), exactly matching
the Arcade mount parameters. Native archive deduplication, lookup and lifetime
remain responsible for the payloads. No model-cache retry or forced resurrection
is added. Resource snapshots include the model pointer at+4; dictionary entries
or metadata flags alone do not establish loaded/constructed models.


## Vehicle observer presentation (2026-11-30)

`pc_story_vehicle.inc` and patch3070 retain the original movement/vehicle packet
formats. PC mouse aim changes native gun data+24 (yaw) and+1C (pitch), while
original35B5D0 sends the player's separate camera angles. Sending sampled body
heading alone also failed live. For owned canonical gunner seats3/4, the
synchronous serializer carries the gun angles in those existing mounted look
fields and restores both local camera fields without changing registers/cursor.
Drivers, passengers, stale bindings and other modes retain the native path.

`pc_network_bots_guest_decode` recognizes only the native35D150 vehicle-reference
call (return35D715). After its normal/custom entity decoder has advanced the
cursor, `pc_story_network_vehicle_received` validates the remote human, vehicle,
seat, gun links and authored limits, then applies the received gun
angles before original17CE00 publishes the seated pose through17AEE0. Initial
boarding allows an empty seat; another seat occupant is rejected. Native
17CE00 does not refresh gun+D8, and vehicle dismount can retain that earlier
local operator. The sender checks D8 for local-input ownership; the receiver
uses the canonical seat owner instead. All three
entity-reference routes retain their original ABI. No additional simulation or
animation tick, body-heading cache or independent packet stream is introduced.

Original35BB10 rejects locally owned vehicles, decodes physics, calls165A40,
then unconditionally subtracts entity+1A8 from physical+140. Physics flag8000
requires direct origin publication; the extra subtraction lowered the observed
Scotland truck by0.3952 units and displaced it horizontally. The scoped167780
wrapper recognizes only that receiver call (return35BD41), validates the rigid
handle/generation/owner and reruns165A40 for origin-mode vehicles before the
original model publication. Native sleep/wake, quaternion and velocities remain
unchanged. No persistent identity cache or second wire protocol is introduced.

`test_story_original_vehicle_presentation` executes the supported US movement
serializer/35D150 receiver, vehicle sender/receiver, physical lookup, bounds
transform and publisher. It covers origin modes, awake/asleep, owner rejection,
canonical human/seat checks, initial boarding and camera restoration. Original
model-layer reset/seat-pose notifications are controlled fixture services; live
acceptance checks real poses. Sender, receiver and origin mutations must fail.
The existing menu CI selection runs it. `story_pair_game.py --load-probe
--lobby-controls --mission 1 --players 2 --vehicle-probe` uses the current native
Online menus, isolated Tools flight only for setup, ordinary E/mouse mounting
and turning, native pause Restart Checkpoint between owner roles, and read-only
body/physical origins. See STATUS for measured live
acceptance; CPU fixtures alone do not establish rendered vehicle alignment.

The bounded observer's legacy `story_checkpoints` field contains bookmark masks
at bookmark+4; `story_checkpoint_indices` reads the actual index at+0. Mask3
means bookmarks0/1 are present, not index3. Native17D1D0 selects a seat from
its authored local entry vector at seat+20/+24/+28, transformed by the physical
matrix and entity origin. Boarding requires horizontal distance<2, inward
facing (dot<-.2), a clear ray to the seat's model point and native A/Use input.
Use a point slightly outside that entry; the occupied gunner camera position
can be inside the truck bed and is not a valid boarding setup point.

## Host-owned progress (2026-12-29)

`pc_story_snapshot.inc` copies the original checkpoint world buffers from host to
guest: script rows75CCA4, objectives75C144/75C140 and entity tables6F2ED8/6F1E1C/
6F32E0. Row order and sizes come from the same mission file on both peers. Column0
of the entity tables is a local handle and is never replaced. Zero runs are packed. The host
sends224-byte reliable parts, four per frame and the rest before its own reload; an incomplete guest asks again after90 ticks.
`StoryCheckpoint` repeats every60 ticks with reload epoch, full bookmark mask and
snapshot checksum. A guest first captures locally (own inventory), then
`story_checkpoint_adopt` overlays the host rows.

A reload is never dropped: `story_restart_frame` keeps the host's epoch pending
until its checkpoint is complete, and a later epoch replaces a missed one. Before,
two quick host checkpoints left the guest without the bookmark; it refused that
reload and rejected all later Story state. A late join additionally receives a live
snapshot, produced and applied with original6B8B0/227C90/234320 and
6BA10/227D60/237500; both peers restore their real checkpoint buffers afterwards.

Checkpoint capture and reload use `story_progress_session`, not the exact gameplay
flags: a cutscene adds0x200. Before, a checkpoint reached or reloaded in a cutscene
ran on the host alone, unnumbered and unsent, and the guest stayed in the old one
(mission9, 2027-01-01: host reloaded, guest did not, Game Over). Inventory restore
and held-weapon tracking still wait for ordinary gameplay.

Story bodies may receive their script name after their first snapshot. The guest
registers a late name once through original2402B0 (entity+60).

`pc_story_section.inc` (patch3080) replaces61F30 for Online Story. The original
moves the partner in the same update when one player enters another level section.
With replicated players the partner's old position switched the section back and
moved the leader. Now only the host decides; it waits until a moved player reports
from the new section, and each peer warps only the player it owns.
"Reports" means60 unbroken ticks (`story_section_arrived`): the host's own warp
shows the guest there at once, then packets sent before the guest moved return it
for a round trip. Clearing the wait on the first match dragged the host back too.
`pc_story_death.inc`: one Story death ends the mission for everybody. Original
death paths call D3C50 for the player and then the partner;228940 ends the level
once all contexts are16. A replica's next packet (35D480) returns it to2, so the
host could lie dead without Game Over, and a guest's death never ended anything.
Each peer latches D3C50 for its own player; the guest repeats a match-bound report
and the host calls67450(0) one tick later unless success or a scene is running.
The host logs `[PC-STORY-DEATH]`. A warp to a lower floor counts as a fall.
A player in Mission6's mine cart (context state4000, 214F10/212060) leads the
section and is never warped: 25C440 forces state2 while actor+C04 still holds the
cart and actor+C00 no floor, so D9230 faults at0. Partners elsewhere are fetched.
A script starting a cutscene (238100) requests its section and sets flag200 even if
61E90 refused because6D7840 was still loading; flag200 then refuses every retry.
Solo loads the first section synchronously(6915B), online players spawn later.
`pc_story_network_section_load` (patch3090) lets that caller's retry through once.
`pc_story_board.inc` (patch3100) wraps17CF30: script action237C63 seats each player
in a vehicle on the host only, and the guest's on-foot packets ejected it(176960).
The host sends vehicle tag/model/index and seat; the guest boards its own player once.

Online constructors stand at the world origin until `pc_story_network_frame` places
the owned players. That moves the navigation node but not the zone (context+1568),
which9DA10 refreshes. The section choice runs in the same update, so mission2 loaded
CTL6 before CTL1 on every start. Placement now calls9DA10, as667C2 does after a
local load.

`story_scripts_frame` shares which one-shot scripts the host has run. A guest whose
own trigger did not fire starts it after two seconds, cutscenes(action18) at once,
and only while the row is in the original active list78CD8C. In-game cutscenes add
flag200 to7DE458; `story_progress_session` keeps this and the section channel
running then, while NPC/camera replication keeps its strict80008 predicate.

In-game cutscenes share one picture in local co-op: CB3E0 opens camera0, then CB110
clears the visible bit of slot1's camera. On a guest that is its only camera and the
scene stayed black. `story_cine_cutscene_view` sets bit0 of camera+21C again while
flag200 and camera type1B are present.

In-level cutscenes stream their recorded camera through movie ring buffer7DE530
without movie flag20000000, so patch2415 does not hold score packets there. Stock
3578A0 always calls ranking64810, whose table7DE4C0 holds sixteen actors. Mission2
at the castle entrance had2+30: the guest's pointer became FFFFFFFF, camera frames
read0, normalizing gave NaN and ray walk913F0 never returned (black, frozen guest,
host unaffected). Both stock local callers skip64810 in mode10 (681FC,1CE607).
`pc_network_guest_ranking` (patch3165) does the same; the packet still sets7DE318.
Fixture: `test_story_original_config_stages`.

Row+3C of a script instance is a mask of level regions, not checkpoints: 235FC0 lists
a row only while a player stands in one of them. Scotland's lowered bridge has no
door record. Lever script135 toggles entity DRAW (data+AC); the level's own save
callback1E4740 stores it in75B628, which227C90 copies to75C140, so checkpoints carry it.
A stationary gun (entity type200, state at data+10, operator at data+D8) is entered
locally by B4B60: context state20, then40. The controller packet names the gun and
the host mounts its copy of that player through35D67F, which also shows the operator
and the turning gun. Without a match35D6BE orders the owner back to state2 (358590),
which threw guests off after about0.1s. The original reference is the runtime ID at
entity+230, which differs per peer after NPC construction, so `pc_story_world.inc`
gives type200 the shared world key. Unnamed guns use their position. The key is not
used to publish removal of guns or cameras.

The mission clock (HUD+173C seconds, +1744 failure callback) is counted by the host.
The cinematic snapshot carries `countdown`; the guest shows it with its warning sound
and never runs the failure callback itself.

Mission2's tank keeps its state machine in globals 78B560..5C8 and picks goals from
the peer's own random stream. `pc_story_tank.inc` and patch3130 wrap its update
255550 and the level's impact routine1E4030. The host sends state, timers, goal,
place, track speed, guns and health every third tick. A guest waits for the first
snapshot, runs the original update between snapshots, eases small errors and enters
the open hatch or the wreck through the original damage step255EF0. Its tank has a
shared world key, so gunfire is requested from the host. A shot's owner reports a hit
on the hatch (parts15..17) or on the entity CMDR; the host replays that through
1E4030 once. Damage by the guest's own copy is discarded.

Scotland's background planes are launched by2311F0/230F80, which rolls route and
model on each peer's random stream4E7950. `pc_story_plane.inc` and patch3160 send the
host's random state with each launch; a guest skips its own launch and repeats the
host's roll at the original's next call.

Scotland's submarine crane (CCRA,1E5EB0) reads controls only on its operator's peer.
`pc_story_crane.inc` and patch3161 send position, drop, spin, clamp, trigger and the
held target's name; every copy runs the original update on them. Only the operator's
claw decides a grab, a missed one is repaired by name, and1E69E0 refuses a second operator.

Loose props of type80 (barrels; callbackAE830) are locked in every network game by
6B02F, which sets body flag400000 after3533F0; the Uplink filter34EB00 rejects that.
Story answers "no network" for caller6B034 and that type only. `pc_story_props.inc`
then shares them under their world key (authored place, never the name, which a script
may add later). The host's body state counts, except while a guest's Uplink holds the
prop (entity2DC/2E4) and until its throw rests. Hits travel by the world key; the host
reports a broken prop and the guest repeatsAE830 with the blast left to the host's
effect relay. A slow repeat covers lost messages and late joiners.
Authored barrels sleep slightly inside the floor: a resting prop is presented only when
it is out of place, then put back to sleep (1677E0), or the floor makes it hop. The
wreck of a broken prop stays shared.

Breakable scenery (type1, damage callbackBD650 or1F0F30, for example Mission4's crates)
stays in the pool when it breaks, so the removal message never names it. The guest's hit
runs on the host only; its own whole copy blocked the way. The host sends `StoryBreak`
(world key) once reliably and repeats one per six ticks; the guest callsBD650 with an
ordinary sourceless hit (kind1) and without the destroyed callback (entity158). Not
covered: group callbacks such as1ED340 (barrel stack FBRL), which need the shooter.

Heat-seeker locks:259930 steps through the actors, then the lockable objects
(list716148, count7B625C), and marks what a player sees. Its bound lets the first object
through with the actor record behind the list, then asks3568C0 about that record's
player. Solo always answers yes; online it said no, so Mission4's helicopter (TRCP)
could not be locked and the mission stopped there. `pc_story_network_actor_active`
answers yes for caller259A83 once index5201EC is past the actors (74C37C).

Helicopter hits: each peer flies TRCP on its own path, so its world key uses the name,
not the place. The host shares hit count78B680 (`StoryHeli`); the guest gives its copy the
missing hits through24E580 (kind2A) and the crash runs there too. The copy removes itself,
so the host's keyed removal skips it, and it is not a shared loose prop. Mission4 has two:
the count travels in states7 and8 only and dies with the copy. The path is not
synchronized.

Mission3's shell machine (models45E/45F, use callback1FA830, update1FA880) makes a loose
shell (type1, model460) at one fixed place; its impact1FA6A0 raises blast profile4/23.
Only that blast opens doors with callback1FBE20 (SDBU, FBSD), through B0FB0. The shell is
shared like a barrel, without the repeated removal: the next one has the same world key.
The host's blast is relayed for show, a guest's own copy neither explodes nor disappears
(returns1FA6FA/1FA700), and the host reports the broken door so that the guest repeats
B0FB0, with damage10000 in the
hit context(+20): B0FC7 ignores a hit that does not exceed the door's life. Without that the door stayed locked for the guest and ended the mission for them.

Thrown grenades (projectile flag400, kinds12..15) and sticking mines and TNT
(flag200, kinds16..19; TNT47 launches as mode29) are launched beside the
weapon in hand and have no original network path. `pc_story_throw.inc` and patch3140
wrap the launcher1B7680: the thrower's peer sends mode, part and the six vectors; the
others launch a copy for that character. The host sends NPC throws and passes guest
throws on. Charges held as the weapon (TNT47) use the same exact launch; other peers
suppress the one their shot replay would aim by itself. The launch carries the thrower's
camera (entity150+B4) for projectile+40, the origin of the first wall check. A copy never requests damage. The sender is matched to its human slot through
the player table (777244/77728C); peer+3C is not a slot number. A rejoining guest
restarts its numbering, so the host clears that slot when it answers the request.

A projectile's visible models (record +A8, +18C, +190; 85 records of 22C bytes at
[737BD4]) are ordinary type1 props. A shared launch starts at the same place on both
peers, so they can hash to the same world key. The host's explosion then removed the
model of a guest's grenade that was still flying, and F2C68 read freed memory: the
guest's game crashed in Mission3. `story_world_projectile` keeps such models out of
removal messages on both sides; their keys stay valid for shots at a charge. DC550
marks the record free before DC2F0 deletes the models and clears the links, so test
the link, never the record's kind.

A guest's own mission script can construct an NPC a few ticks after the host's
snapshot already created it in the same slot. DAC30 clears the whole actor record
without DAAE0's retirement, so the first body's held weapon models (type20, hand
record+E8) stayed drawn in the air. `pc_story_network_npc_constructor` destroys a
guest NPC slot's attachments before the original constructor; hosts and human slots
keep the original order.
The running voice (+E8C) and lip track (+E90) pass to the next body of the same kind
within60 ticks, also when another kind held the slot in between.

Level-script speech runs on both peers and the host also sends its lines, so a
guest heard each one twice, a few ticks apart. `pc_story_dialogue.inc` pairs the
guest's own script call (return233DEF) with the host's copy for600 ticks: the
second is skipped and the script adopts the running voice (+20) and speaker (+24).
Lines without a speaker in the level (radio) use164310; patch3162 sends the script
call (return233E09) the same way with slot32. Other164310 callers stay local.

A line that arrives just before the guest's script replaces the speaker's body would
lose its voice with the first body: `story_dialogue_spoken` repeats it once on the new
body (+2C changed, same spawn, no voice running) within60 ticks.

Section clips unload per peer:5C2F0 sets their7E03C0 index to-1 and peers change
sections at different moments. `pc_character_pose_present` therefore resolves every
host clip locally first. An absent primary clip keeps the valid local one or the
original idle25; an absent crossfade is dropped. Index-1 reads the word before the
7E3954 table as a clip and faults in59320. Test: `character_limb_pose.c`.

`tests/network/story_lobby.c` covers lossless transfer, local handles, missed
epochs, resend, late join, one section change per crossing and missed scripts.

## Peer removal after a transition and object numbers

Both wrappers are in patch3166; `story_lobby.c` `campaign_network_matrix` covers them.

Reliable packets sent with the sixth argument of353990/353820 set (doors23/24, hits17,
objects1B, others) carry the low four bits of match number541CD8. Receiver35588B
ignores another number without acknowledging. A transition raises the number in the
frame play ends, so an unanswered packet stayed in resend table76ADF0 until353088
removed the peer after20 tries of3 s. Observed 2027-01-01 at a played mission2 end:
62 s into the transition the host sent removal7, and the guest continued mission3
offline. The packet itself was not captured; the silence limit(30 s), join refusal and
a guest's own leave were ruled out. `pc_story_network_resend` frees such entries before
352FF0 and logs `[PC-STORY-RESEND]`. Packets sent through353A90 are unstamped and keep
their retries. Uncut movies alone are harmless: 62 s and90 s kept both peers.

Entity+230 names objects in messages (359400/359390) but came from private counter519750.
The host also counts bodies, drops and pickups, so later sections differed (tank606/596).
`pc_story_network_number` derives it from type, name, model and start position, marked
20000000, with the next free value for twins. Bodies8 and pickups64 keep the host number.

## Late lobby roster

Roster packet354A00 sets match number541CD8 on a guest without checking its age, and it is
unstamped, so it repeats every3 s until answered. If the lobby copy is lost and the host
starts at once, the repeat arrives during play. Measured 2027-01-02 with the guest's line
muted only between lobby entry and the intro: number3 became1 for1.5 s, the host counted60
mismatches, 3563C0 set the guest to peer state4 and resent the start. A playing guest never
reports loaded again, so the host sent it no movement for the rest of the mission while the
guest's own movement still arrived. `pc_story_network_roster` (patch3168) keeps the number in
phases10,14 and15 and logs `[PC-STORY-ROSTER]`; joining phases still take it from the roster.
The same timing on two devices then logged the late roster once and kept host movement.

## Partners on moving lifts

Receiver35D150 writes packet feet into context+A8, body+64 and actor+BFC. Mission2's
courtyard lift falls about5.5 m/s; measured 2027-01-02 on two devices, the guest drew the
host up to1.82 m above it, while the host drew the guest correctly. Actor+C04 is the object
a body stands on, also for remote bodies. `pc_story_network_ride` (patch3167) keeps the
local height while that object moved within the last second and the received height lies on
its recent path. Horizontal motion is unchanged. The falling lift also leaves its rider
airborne for single ticks, and the packet then carries state 4: with 200 ms of test latency
one such packet left the host 3.4 m up for the rest of the ride. State 4 therefore keeps the
ride, and a body left behind returns to its last standing height for one second. A jump on a
moving lift is drawn on the platform. Contact can be missing for one packet: dropping the
platform history there let heights through for 20 ticks, so it is kept for a quarter second.
The guest's tick7DE318 follows the host and can step back by one under latency. Treating that
as a restart lost the history and drew the host1.4 m up for 20 ticks, twice per ride; only a
step back of more than a second starts a new history.
`campaign_ride_matrix` covers it.

## Game clock steps

The guest's7DE318 follows the host's clock and steps back a tick now and then (twice in a
25 s lift ride at100 ms per direction). An unsigned `now-then` then reads four billion, so
a guest dropped the plane launch, NPC shot or waiting line it had just received, and no
longer recognised a line it was already speaking. Shot packets even carry the host's tick,
so a guest running behind dropped those regularly. Every check for an expired event uses
`story_elapsed` (`pc_story_clock.h`): up to a second back counts as no time, more is a new
timeline. Send intervals keep the plain difference; there a step costs one extra packet.

## Tank wreck position

Routine255C20 spawns solid hull298 and turret297 at the local tank, stores the hull in78B5B8
and parks the tank at0,20,0. Peers' tanks differed by about0.5 m, so the wrecks did too:
a host standing still beside its wreck was pushed0.47 m out of the guest's copy between
packets. A dead-state snapshot now carries the host hull's position and angles, and the
guest moves its tank there before the original destruction step. Late joiners use it too.

## Slow line for device tests

`TSFP_TEST_NETWORK_LINE=delay_ms,jitter_ms,loss_percent` makes the companion bridge hold or
lose received packets. It is off without the variable. Set it on both devices: each side
delays what it receives, so 100 ms each adds 200 ms round trip. Order is kept because the
relay path rejects overtaken packets. `test_online_line.py` covers it.
