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
