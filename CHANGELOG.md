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
