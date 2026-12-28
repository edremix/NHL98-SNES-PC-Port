# NHL 98 SNES PC-Port by edremix

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

Unofficial Windows and Android runtime packages for NHL 98 (USA), Windows release 1.3.2.
**No game ROM is distributed. You must provide your own original NHL 98 (USA) SNES ROM.**

<a href="https://www.buymeacoffee.com/edremix" target="_blank"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy Me a Coffee" style="height: 60px !important;width: 217px !important;" ></a>

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/J3J51IXR7B)


## RecompLauncher (portable Windows release 1.3.2)

Use the **Windows-x64.zip** portable build, not the legacy setup EXE. Extract it and add the folder in RecompLauncher's Developer tools, or install the published portable release from the catalog once listed. Pick your own NHL 98 (USA) `.sfc`/`.smc` ROM in Easy Setup, choose settings on the game page, and press Play. Extract zipped ROMs first. No ROM is included.

The root `recomplauncher.json` ships next to `NHL98Recomp.exe` in every portable ZIP produced by `scripts/package_recomplauncher.py`. Launcher-managed settings, saves, key bindings, mods and logs go only under `recompdata` (`RECOMPLAUNCHER_DATA`). Standalone behavior stays unchanged. No old saves or settings are automatically copied. The Android 1.3.0 APK keeps the same package and signing key and adds the upstream save door for its private save folders; PC/phone save sharing is not declared.

Version 1.3.2 fixes Windows display settings and sets borderless fullscreen as the first-launch default; 1.3.0 added eleven original exhibition/playoff achievements through the official SDK. Online awards require RecompLauncher set review/activation; see [Recomp Achievements](Documentation/RecompAchievements.md).

See [integration/build instructions](integration/README.md), [launcher setup](Documentation/RecompLauncher.md) and [validation/remaining standards](Documentation/RecompLauncher-Report.md). The pinned clean-checkout sources, cumulative Windows/Android patches and build scripts are in the [ROM-free source kit](https://github.com/edremix/NHL98-SNES-PC-Port/releases/download/v1.3.2/NHL98-1.3.2-ROM-free-clean-source-build-chain.zip).

## Downloads

Open this repository's **Releases** page and download:

| Platform | Release asset | Requirements |
| --- | --- | --- |
| Windows portable / RecompLauncher | `NHL98-1.3.2-Windows-x64.zip` | Windows x64 |
| Windows | `NHL98-1.3.2-Windows-x64-Setup-Without-ROM.exe` | Windows x64 |
| Android | `NHL98-1.3.0-Android-arm64.apk` | Android 8.0+, ARM64 |

The Windows installer asks for the ROM location and integrates a verified local copy. On Android, tap **Select NHL 98 ROM** after installing. Different revisions, regions and patched ROMs are rejected.

Expected ROM SHA-256: `8113c2cedafc8fd5a56c8638ae340fb275f263ff5c5e18d04dc6c3ebc5cfffee`.

## Features

- Original unfiltered graphics and original-style app icons.
- Windows display presets up to 5120 x 1440. Android Original 4:3 or Fill screen. Filled wide modes stretch the image; they do not expand the playing field.
- Android touch controls and SDL gamepad support.
- Android saved-game ZIP export/import with integrity checks and automatic prior-save backup.
- Selectable Windows installation folder and optional saved-game import with conflict backups.

## Installation and saves

- [Windows installation and setup](Documentation/Windows-Installation-and-Setup.md)
- [Android installation and setup](Documentation/Android-Installation-and-Setup.md)
- [Validation and known limits](Documentation/Validation.md)

Close the game before backing up saves. Update Android in place; uninstalling deletes private app data. Export saves outside app storage first. Keep an independent backup before restoring or moving files.

## Version and status

Windows release 1.3.2 and Android 1.3.0 include the official RecompAchievements SDK and eleven original events; Android version code is 9. Original rendering and accepted audio behavior are retained. This remains a mostly interpreted SNESRecomp hybrid. Online awards require hosted-set approval; physical Android and unassisted full-campaign qualification remain outstanding.

## Notices

This is an unofficial fan project, not affiliated with or endorsed by EA, the NHL or Nintendo. Original game rights remain with their respective owners. No ROM download links are provided. Please do not upload ROMs, save files containing personal information, or private signing material in issues.

SNESRecomp is distributed under PolyForm Noncommercial 1.0.0; retained third-party components have their own terms. See [licenses](licenses/) and the notices bundled with each package. No blanket MIT license is asserted for this project or the original game. The downloadable source kit contains only ROM-free source archives, patches, documentation and build scripts; no ROM, local ROM path or private signing material is included.

## Screenshots

Captured from the Windows game renderer at the stated output resolutions. Original artwork is unchanged. Fill modes stretch the original view; they do not reveal additional playing field.

### 16:9 - 2560 x 1440, Fill

![16:9 gameplay](screenshots/NHL98-Gameplay-16-9-Fill-2560x1440.png)

### 32:9 - 5120 x 1440, Fill

![32:9 gameplay - stretched](screenshots/NHL98-Gameplay-32-9-Fill-5120x1440.png)

### 32:9 output with original 4:3 proportions

![32:9 output with side bars](screenshots/NHL98-Gameplay-32-9-Original-4-3-5120x1440.png)
