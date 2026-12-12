# RecompLauncher support report — 1.2.0

## What was added

- Root `recomplauncher.json` with a direct Windows executable start, required USA ROM input, verified size/CRC32, real INI settings and save/log/mod folder actions. No preparation step or ROM is included.
- Opt-in `RECOMPLAUNCHER_DATA` storage for settings, keybindings, ROM-path cache, saves, mods, diagnostics and session logs. Invalid data directories fail closed. No existing data is automatically migrated.
- Launcher-managed startup disables the rebuild/relaunch path; SDK toolchain acquisition/update and rebuild entry points also have guards for future SDK-enabled builds. The currently compiled executable has no linked SDK self-updater.
- ROM-free portable ZIP packager, integration patches, regression smoke test, setup documentation and the official themed launcher badge. The original standalone startup behavior is retained.
- Android 1.2.0, version code 7, with the upstream RecompSaveDoor provider unchanged. Access is restricted by its signed-RecompLauncher caller verification and save-folder allowlist. Existing package identity and signing certificate are retained. Native gameplay/audio libraries are unchanged.

## What was checked

- Windows executable built successfully. Current upstream Draft-07 JSON schema validation passed using AJV.
- Automated Windows checks passed: managed first start, repeated start preserving settings/keybindings, rejection of an incorrect ROM, missing/relative data-directory rejection, and no-argument standalone startup. Managed writes stay outside the installation and unrelated working directory.
- ROM size and CRC32 come from the project's verified USA ROM identity, not a guessed database entry. The runtime also checks identity.
- Android release APK signature, package/version, ROM exclusion, provider manifest and DEX class presence were checked. ARM64 native libraries remain byte-identical to the accepted audio-update build; APK/native 16-KB alignment was verified.
- Packaging uses an explicit allowlist and checks ZIP integrity, root executable/profile placement, and exclusion of ROMs, saves, settings and signing files.

Not tested: an actual RecompLauncher installation/Developer Tools session, physical Android provider/cloud-save exchange, controller-only launcher navigation, TV devices, Linux/macOS or Proton. Automated Windows startup uses dummy SDL drivers; it does not qualify all interactive menus. Save interoperability between Windows and Android has not been established, so `android_saves_shared` is intentionally absent.

## Remaining Recomp Standards

- Medium — Accept ROMs inside ZIP files directly. Currently extract an `.sfc` or `.smc` first; the profile advertises only these supported formats.
- Large — Native Linux/macOS releases and their platform qualification. Only Windows x64 and Android ARM64 were built.
- Medium — End-to-end RecompLauncher device testing, Android backup/restore and controller/TV navigation qualification.
- Small — Further controller glyph/Big Picture presentation polish after interactive testing.
- Medium — Modern standalone per-user storage and migration. This change only opts into launcher-provided storage and preserves existing standalone behavior.
- Medium — Production RecompAchievements set approval and device qualification. Three original events are implemented in 1.2.1; see RecompAchievements.md. Separate RetroAchievements login remains disabled.
- Large — A fully public, reproducible source-build/CI distribution. This repository distributes binaries and source integration patches; existing generated ROM-derived source is not published.

## Uncertainties and release handoff

The portable ZIP and signed ROM-free APK are prepared locally for 1.2.0. They need attachment to a GitHub release to become discoverable downloads; adding the manifest to the repository alone does not publish binaries. The existing 1.1.0 installer is not a portable launcher build. Android save access still needs verification with the signed production launcher on a device.

Developers can sign in free with GitHub at <https://recomplauncher.com/dev>, claim the project and request the Verified badge. Approval is handled by RecompLauncher.
