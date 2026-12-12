# NHL 98: first three Recomp Achievements

Status: implemented and locally tested, **not yet activated as a hosted launcher set**. This is a new, original events set; no NHL '94 RetroAchievements rules, text or artwork are copied. The separate RetroAchievements service is disabled.

## Scope and set

The three events are `nhl98_first_goal`, `nhl98_first_win`, `nhl98_shutout_win`. See nhl98-achievements.json for stable numeric IDs, original titles, points and descriptions. Only exhibition matches with human players on one team and the CPU on the other qualify. Both home and away sides work; human-vs-human, CPU demonstrations, skills/shootouts and other modes are excluded. Normal NHL teams only. A single exhibition win is not marked `type: win`: it must not claim the entire game Beaten.

New goals are observed score increments, not an already-positive score. Wins require observation from a clean opening (period 0, 0:0, initial clock), through each regulation period, into the final result. An ordinary lead, pause, intermission, loss or draw does not qualify. A conceded goal prevents a shutout. Seat changes, implausible score jumps and skipped periods invalidate full-match credit. Repeated result frames do not repeat an event. A rematch can qualify again.

State loads reset the observer, call rl_ach_save_loaded and mark the session Casual. Loading a winning result cannot unlock anything. Joining a match in progress permits a later newly scored goal but cannot inherit its win. Run-ahead/rollback restores are excluded from player-load notifications. Input scripts and enabled mods mark unlocks Casual. This is not a security certification against arbitrary debugger/memory tampering.

## Build from the existing 1.2.0 integration

Apply the matching `recomp-achievements-windows.patch` or `recomp-achievements-android.patch` at the corresponding full source root, using `git apply --check --ignore-space-change` first and then `git apply --ignore-space-change`. Copy the four nhl98_achievement_state/nhl98_achievements .c/.h files into src. Windows also needs nhl98_achievements_test.c in src. No shared engine changes or generated ROM code are part of these patches.

Install the official SDK as third_party/recomp-achievements, pinned to commit **3b95f14d195a56e24cc12608d52b408398bd561a** of https://github.com/elripalda/RecompAchievements. Keep its LICENSE and third-party notices. Build NHL98Recomp normally (plus target nhl98_achievements_test for tests); Android uses the existing signed `-PbundleRom=false` build. Android is version 1.2.1/code 8, same package/signing certificate, with INTERNET solely for the SDK's localhost channel. LauncherActivity forwards RL_SESSION to GameActivity; SDL supplies it to the native SDK. Gameplay/render/audio core choices stay unchanged.

## Local test mode

Set RL_ACH_TEST to the absolute path of nhl98-achievements.json and RL_ACH_TEST_LOG to a chosen writable log file before starting the game outside RecompLauncher. The SDK logs each event and its title. These are local test messages, not awards on an online account. Neither ROMs nor snapshots are included.

Run nhl98_achievements_test.exe for the observer regression cases. Run tests/achievements_engine_smoke.py with --exe, --rom and a new --work directory for the scripted full-engine integration fixture. Optional arguments are private 128-KB WRAM captures: loading or attaching to each must emit nothing. tests/achievements_pipe_smoke.py exercises the actual Windows game's named-pipe channel; it requires your ROM and a private 0:0 mid-match snapshot with P1 on the away team. That fixture changes one score using the existing script harness and verifies Casual markers. Never connect that test to a real ranked session.

## Memory-map evidence (USA CRC32 03cad2d2)

Offsets below are zero-based, little-endian 16-bit WRAM offsets, not ROM addresses.

| Offset | Meaning / validation |
| --- | --- |
| 0x1870 | Match-context selector, 11 during the tested exhibition path |
| 0x187f | Game mode, 0 exhibition; other modes excluded |
| 0x12ce / 0x12d0 | Home / away goals; controlled probe confirmed 0x12ce is the right-hand scoreboard team, 0x12d0 the left |
| 0x17f0 / 0x17f2 | Home / away team IDs |
| 0x17dc .. 0x17e4 | Five controller assignments: 1 home, 2 away, 0 unassigned, 3 CPU; cross-checked against the controller-selection route and guest human-count logic |
| 0x1128 | Period: 0/1/2 regulation, 3 overtime, 4 completed result |
| 0x112a / 0x17da | Seconds remaining / initial period duration |
| 0x10ce bit 0x40 | End-of-match processing flag, checked alongside completed period and score |

Read-only inspection of the user's ROM confirmed the goal-counter update and the period/result transition. Controlled full-engine runs confirmed 0 -> 1 -> 2 -> 4 and the scoreboard mapping. No ROM bytes/disassembly or raw WRAM/snapshot fixtures are distributed in this repository.

## Publication handoff

The SDK hello/list/quiet/peek/event/save_loaded/casual channel was tested locally against a named-pipe test peer, not the production launcher. To activate online awards, claim the project at https://recomplauncher.com/dev, confirm the catalog game ID (`nhl98-snes-pc-port` is the current integration ID), and submit nhl98-achievements.json for the hosted set. Have RecompLauncher review the set and the tested binary versions. Do not claim online activation, cross-platform achievement sync, leaderboard or Beaten status before that review. The SDK's hello ID is advisory; the hosted list's ID must match the catalog.

Physical Android, production launcher/account unlocks and controller-only achievement UI remain untested. Windows engine integration tests deliberately manipulate score/time using scripts and are marked Casual: they verify event wiring and game-state boundaries, not an unassisted full-match playthrough.
