# NHL 98 SNES PC-Port by edremix — Recomp Achievements 1.3.0

Eleven original achievements for human-controlled teams against the CPU in exhibition and playoff matches. This is an original NHL 98 events set, inspired by hockey challenges rather than copied RetroAchievements rules, descriptions or art. The separate RetroAchievements login/service is disabled.

| ID | Achievement | Requirement | Points |
| --- | --- | --- | --- |
| 1 | Light the Lamp | Score a new goal with your human-controlled team in an exhibition or playoff match against the CPU. | 5 |
| 2 | Final Horn, First Victory | Win an exhibition or playoff match against the CPU, playing from the opening face-off through the final result without loading a save state. | 10 |
| 3 | Keep the Net Clean | Win an exhibition or playoff match against the CPU without conceding a goal, playing the whole match without loading a save state. | 10 |
| 4 | Hat Collection | Score a third goal with the same player in one exhibition or playoff match against the CPU. | 10 |
| 5 | Extra Skater, Extra Goal | Score on a power play with penalties enabled against the CPU. | 10 |
| 6 | Outnumbered, Not Outscored | Score short-handed with penalties enabled against the CPU. | 10 |
| 7 | Discipline Wins | Win a complete match against the CPU without a penalty, keeping penalties enabled throughout. | 10 |
| 8 | Opening Round Secured | Clinch the first playoff series with a full-match win against the CPU. | 10 |
| 9 | Through to the Conference Final | Clinch the second playoff series with a full-match win against the CPU. | 25 |
| 10 | A Place in the Final | Clinch the third playoff series with a full-match win against the CPU. | 25 |
| 11 | Lift the Stanley Cup | Clinch the championship series with a full-match win against the CPU. | 50 |

Both human team sides and cooperative players on the same side are supported. Human-vs-human games, CPU demonstrations, regular-season simulations, practice, skills and shootouts are excluded. Normal NHL teams only. Power-play, short-handed and penalty-free awards require penalties enabled. The penalty-free award also requires no penalties or penalty minutes and no disabling of penalties at any point in the full match.

Wins require a clean opening (0:0, period 0, initial clock), all regulation transitions and a completed winning result. Loading a winning result does not award anything. A loaded mid-match snapshot cannot inherit a full-match win. A subsequent genuinely new goal can still count Casual. Switching teams/seats, skipped periods and implausible score changes disqualify full-match credit.

The hat trick uses the scorer's individual goal count, not the team total. Goal strength comes from a new official goal record, checked for stable contents after the scoreboard changes. A playoff award requires both a fully observed human win in a possible clinching game and an actual increase in that team's series-won counter. Winning an ordinary game in an unfinished best-of-seven series is insufficient. Supported formats are single-game and best-of-seven playoff series. Saving/closing between matches is allowed; loading an in-progress match disqualifies its full-match credit.

The championship achievement has type `win`, so a reviewed hosted set can mark the game Beaten when the Cup is earned. Mastered requires all eleven. Ordinary saves are not changed; RecompLauncher owns account awards and persistence. Save-state loads, scripts and enabled mods are reported as Casual. Arbitrary external memory tampering is not security-certified.

**Online awards require RecompLauncher hosted-set approval and activation.** The library, set and tested binaries are ready; publishing a GitHub release does not activate account awards by itself. Physical Android and production account/launcher unlocks remain untested.

## Play and test

Use the ROM-free Windows portable ZIP with RecompLauncher, or the installer for standalone Windows play. Android keeps package io.edremix.nhl98 and the existing signing identity; version 1.3.0/code 9 updates in place. Its INTERNET permission enables the SDK localhost channel, and LauncherActivity forwards RL_SESSION to the SDL activity. No game-side account/server requests are enabled.

For offline SDK testing, set RL_ACH_TEST to the absolute path of achievements/nhl98-achievements.json and RL_ACH_TEST_LOG to a writable log path, then start outside RecompLauncher. This writes test events, not online account awards. Official SDK: https://github.com/elripalda/RecompAchievements, pinned commit 3b95f14d195a56e24cc12608d52b408398bd561a.

Validation covers observer regressions and captured states, actual-engine controlled goal records and all four guest playoff-clinch transitions, SDK Windows pipe messages, the existing standalone/managed startup checks, and signed ROM-free Android package/signature/16-KB alignment checks. Controlled engine fixtures deliberately set scores, goal metadata, clock and initial playoff progress; they are marked Casual and are not an unassisted campaign playthrough.

## Maintainer build

Apply the matching recomp-achievements-windows.patch or recomp-achievements-android.patch at the corresponding full source root **after the existing 1.2.0 RecompLauncher integration**. Use git apply --check --ignore-space-change first, then git apply --ignore-space-change. Copy the four nhl98_achievement_state/nhl98_achievements .c/.h files into src. Windows also needs nhl98_achievements_test.c. These patches are cumulative through 1.3.0; do not apply the obsolete 1.2.1 patch first. No generated ROM-derived source is uploaded.

Install the pinned official SDK as third_party/recomp-achievements, preserving LICENSE and third-party notices. Build NHL98Recomp and nhl98_achievements_test normally. Android uses the existing signed -PbundleRom=false build. No shared engine gameplay, rendering or audio code is changed.

Run the observer executable for deterministic positive/negative checks. Optional arguments are private WRAM captures; attaching to those must unlock nothing. The Windows pipe smoke test requires your ROM and a private 0:0 mid-match snapshot with P1 away. The full-set engine test additionally requires the private marked Sharks-vs-Canucks playoff controller-menu fixture and its matching WRAM/SRAM dumps, all produced using the player's own ROM. No copyrighted fixtures are shipped.

## Verified USA memory map (CRC32 03cad2d2)

All WRAM words are little endian, offsets in a 128-KB buffer. Home goals 0x12ce, away goals 0x12d0 (opposite the displayed left/right ordering); teams 0x17f0/0x17f2; controller assignments 0x17dc..0x17e4 (1 home, 2 away, 3 CPU, 0 unassigned). Game mode 0x187f: 0 exhibition, 3 playoffs. Context 0x1870 is 11 for exhibition, 3 for playoff play. Period 0x1128: 0/1/2 regulation, 3 overtime, 4 completed. Clock 0x112a, initial duration 0x17da, result flag 0x10ce bit 0x40. Penalties enabled 0x1887 == 1, verified by toggling the actual Game Options control. Penalty counts 0x128a+2*side, minutes 0x128e+2*side.

Goal-record byte length 0x20e8, six-byte records at 0x20ea: timestamp (2 bytes), strength/side byte, scorer, assist 1, assist 2. Strength is 2 + scoring-side player advantage; bit 7 is away. Player goals are bytes at 0x1436 + 26*side + player index. The observer waits for stable complete records and valid distinct scorer/assist IDs; it never infers power plays from offside/icing counters.

The active save slot is WRAM 0x2024. SRAM bank 30:6000 maps to offset 0, bank 31:6000 to offset 0x2000. Per-slot playoff team IDs are 16 bytes at 0x1bbd; series-won counters at 0x1e8d. The guest updates a team's counter only when its series ends. The 16-team fingerprint and slot are retained while result processing temporarily changes game context. Best-of-seven is selected by the game's global SRAM 0x3ec7 option: when enabled, the active match record (bank 7F pointer at WRAM 0x2bf0) supplies its series index at +0x38, selecting SRAM 0x1e7e+index, with home wins in the low nibble and away wins in the high nibble. A human with three wins can clinch; earlier game wins cannot arm a series award. Counter jumps, invalid/changed brackets and imported result states do not qualify.

Only offsets, descriptions and original integration code are published. No original ROM bytes, disassembly, RAM or snapshots are distributed. To activate online awards, claim the project at https://recomplauncher.com/dev, confirm the catalog game ID (current integration ID nhl98-snes-pc-port), then submit nhl98-achievements.json for review. Hosted set IDs must match the catalog; the SDK hello ID is advisory.
