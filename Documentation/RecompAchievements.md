# Recomp Achievements — 1.2.1

Three original achievements are implemented for exhibition matches against the CPU:

| Achievement | Requirement | Points |
| --- | --- | --- |
| Light the Lamp | Score a new goal with the human-controlled team | 5 |
| Final Horn, First Victory | Win from the opening face-off through the final result | 10 |
| Keep the Net Clean | Win a complete match without conceding | 10 |

Both home and away teams are supported. Human-vs-human, CPU demonstrations and other game modes do not count. Loading a saved result does not award a win; a loaded mid-match snapshot cannot qualify for full-match victories. Scripts, enabled mods and save-state loads are reported as Casual. Ordinary saves are not modified; the launcher owns award persistence and account syncing.

The Windows ZIP and Android ARM64 APK include the SDK. Standalone play needs no account and adds no network requests when no launcher session is present. Android's INTERNET permission enables a localhost connection to RecompLauncher; no RetroAchievements login or remote game-side service is enabled.

**Online availability is pending RecompLauncher set review/activation.** The local test log is not an online award. Maintainer setup, exact scope, validation and the hosted-list handoff are in [the integration guide](../integration/achievements/README.md).

Verified locally: 136 checks covering the observer and private captured states; all three events through an actual game-engine run; the SDK Windows named-pipe channel; Windows standalone/managed regression tests; signed ROM-free Android build and package inspection. Scripted engine fixtures modify score/time and count as Casual. Production launcher/account, physical Android and unassisted full-match qualification remain outstanding.
