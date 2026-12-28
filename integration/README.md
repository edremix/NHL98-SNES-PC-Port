# RecompLauncher integration and reproducible builds

This repository contains the RecompLauncher integration for NHL 98 and the source needed to reproduce the published Windows 1.3.2 and Android 1.3.0 implementations without distributing a game ROM.

Start with [the pinned source build guide](source-patches/README.md). It identifies the public SNESRecomp commit, SHA-256 pins for ROM-free 1.1.0 base archives, cumulative per-platform patches, dependency versions, build commands, and packaging checks. The cumulative patches include the host/runtime overlays, Windows borderless and display-setting behavior, Android launcher integration, SaveDoor, and achievements. Apply one cumulative patch to one matching clean base; do not stack the legacy intermediate patches on it.

## Build entry points

- Windows: `scripts/build-source-windows.ps1` verifies the ROM-free archive hash, applies the cumulative patch, checks out the pinned RecompAchievements SDK, configures the project's CMake `NHL98Recomp` and `nhl98_achievements_test` targets through `build-local.ps1`, builds both, and runs the 364-check achievement smoke executable.
- Android: `scripts/build-source-android.ps1` verifies and patches the Android base, fetches the same pinned SDK, and runs Gradle `assembleRelease` with `-PbundleRom=false`. Use `-BuildDebug` for a local debug build. Android release signing reads only the existing private `NHL98_KEYSTORE`, `NHL98_STORE_PASSWORD`, `NHL98_KEY_ALIAS`, and `NHL98_KEY_PASSWORD` environment variables; never commit those values or the keystore.
- Patch validation: `scripts/check-source-patches.ps1` checks both archive hashes and applies each patch to a fresh extraction. It fails if the Windows archive has a `rom.cfg` containing local machine paths.
- Windows RecompLauncher package: `scripts/package_recomplauncher.py` packages a built payload with an allowlist and excludes ROMs, saves, config, SDK checkouts, and signing files.

## ROM and release policy

The source ZIPs and Android APK are built with ROM bundling disabled. The generated C source already present in the historical base archive lets a maintainer compile from a clean checkout without a ROM. Players still need their own legally obtained ROM to generate or launch a playable game. Never upload that ROM, private signing files, local paths in `rom.cfg`, or one platform's APK/installer inside another platform's archive.

## Legacy patch files

`recomplauncher-runtime.patch`, `recomplauncher-android.patch`, and the old individual achievement/settings patches document earlier rollout steps. They are retained for historical review only. For a build matching the current releases, use only `source-patches/windows-1.1.0-to-1.3.2.patch` or `source-patches/android-1.1.0-to-1.3.0.patch` after verifying its matching base archive.