
## 1.3.2 — Borderless fullscreen and display settings

- Seed borderless desktop fullscreen before reading RecompLauncher's per-game config, so first launch also starts full screen when its config file does not exist yet.
- Keep RecompLauncher display settings in the Windows runtime config and preserve the original 4:3 picture by default.
- Match the Windows title and executable version resources to Release 1.3.2.
- Rebuild Windows portable and ROM-optional installer packages. Android remains 1.3.0/code 9; no Android binary change.

## 1.3.1 — Windows display settings

- Default Windows launch uses borderless desktop fullscreen.
- Preserve the RecompLauncher Fill/aspect and window-size choices when the host writes config.ini.
- Keep original unfiltered SNES pixels and 4:3 as the default picture shape.
- Android remains 1.3.0/code 9; no Android binary change.

## 1.3.0 — Eleven original Recomp Achievements

- Complete the eleven discussed challenges: first goal/win/shutout, individual hat trick, official power-play/short-handed goals, penalty-free win and four playoff series milestones through the Cup.
- Validate official goal records and actual guest series-won counters; support both team sides and both playoff formats.
- Preserve Casual classification for scripts/mods/state loads, and prevent inherited results or unfinished series from unlocking milestones.
- Ship a ROM-free Windows portable ZIP, Windows installer and signed Android ARM64 code 9 APK, with English setup documentation, set JSON and checksums.
- Hosted online activation remains subject to RecompLauncher review; no RetroAchievements account integration is enabled.

## 1.2.1 — Recomp Achievements foundation

- Add three original exhibition-vs-CPU achievements: first goal, first full-match win and shutout win.
- Observe verified USA ROM state read-only; exclude CPU-only/PvP/unsupported modes and prevent awards from loaded results.
- Report save-state/script/mod sessions as Casual through the official pinned SDK.
- Add signed ROM-free Android code 8 with localhost achievement channel and session forwarding.
- Add observer, actual-engine and SDK channel tests; hosted set activation remains pending.

# Changelog

## 1.2.0 - RecompLauncher support

- Add a ROM-free Windows x64 portable ZIP with recomplauncher.json, Easy Setup, settings, save backups and folder actions.
- Under RECOMPLAUNCHER_DATA, all runtime writes now use that data folder. Existing standalone saves/settings stay where they were; no automatic migration or fallback to old data paths is performed.
- Disable code-generation, toolchain updates, self-rebuild and rebuild relaunch when RECOMPLAUNCHER=1. Disable background controller input for launcher-managed sessions.
- Add rotating session logs and strict ROM validation in managed sessions.
- Android 1.2.0/code 7 adds the unchanged upstream certificate-checked save door, without moving saves or changing native game/audio libraries.
- Gameplay, graphics, save formats and configuration formats are unchanged.

