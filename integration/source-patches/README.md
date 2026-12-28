# Reproducible source builds

This directory contains one cumulative, ROM-free patch for each published 1.1.0 source archive. Apply exactly one patch to its matching archive; do not stack the older launcher/achievement patches on top. The cumulative patches include all host, runtime, fullscreen/display, SaveDoor, Android, and achievement changes represented by Windows 1.3.2 and Android 1.3.0.

## Pinned inputs

| Target | Base archive | SHA-256 | Result |
| --- | --- | --- | --- |
| Windows x64 | `NHL98-Windows-1.1.0-Source-ROM-free.zip` | `CEB362D925374CD9E38FFF91D30D9B36827881F42E74017FFE0DBDB161DDED57` | Windows 1.3.2 source |
| Android arm64 | `NHL98-Android-1.1.0-Source-ROM-free.zip` | `EB8A2964D1AB08F9CBF8B654EF9036B55150F88F69493CBC5773B8C891BB92C4` | Android 1.3.0 source, versionCode 9 |

Both archives are ROM-free and include the generated C source needed to build the recompiled game. The Windows archive has its private absolute `rom.cfg` path removed. Their build roots identify the historical source packaging as 1.1.0; the directory name `nhl98-release-1.0-source` is not the version pin. The exact archive hashes above are authoritative.

SNESRecomp is pinned to public commit `ccfc12996df05ee0ffab7cdd82b1e1d78c64481c` (see each source tree's `framework_pins.txt`). The patches carry title-specific runtime overlays on top of that framework pin, including desktop window/config handling, scaling and full-screen behavior. They do not replace the SNESRecomp base or carry ROM bytes. RecompAchievements is pinned to `3b95f14d195a56e24cc12608d52b408398bd561a`; build scripts fetch that exact commit into `third_party/recomp-achievements`.

## Patch and build order

1. Start with the matching archive and verify its SHA-256.
2. Apply the corresponding cumulative patch with `git apply --check` followed by `git apply`. The patch records the complete delta from that clean archive, so do not apply `recomplauncher-runtime.patch`, the individual achievement patches, or the old 1.3.1/1.3.2 settings patches as additional steps.
3. Fetch the pinned RecompAchievements SDK (the scripts do this automatically).
4. Build using `scripts/build-source-windows.ps1` or `scripts/build-source-android.ps1`. The archive contains `src/gen`; no ROM is needed to compile. A user-owned ROM is needed only for play and must never be copied into this repository or a release package.

### Release patch chronology

The legacy files in `integration/` record the original rollout sequence. This is the order represented by the final cumulative patches:

| Order | Windows | Android | Result |
| --- | --- | --- | --- |
| Base | Windows 1.1.0 source archive + SNESRecomp pin above | Android 1.1.0 source archive + same pin | Clean source tree with the generated game translation units |
| 1 | `recomplauncher-runtime.patch` plus the desktop host/runtime overlay | `recomplauncher-android.patch` plus `RecompSaveDoor.java` | Launcher launch/data paths, setup integration and platform host behavior |
| 2 | `achievements/recomp-achievements-windows.patch` | `achievements/recomp-achievements-android.patch` | Achievement state/events and SDK wiring; SDK commit is pinned above |
| 3 | `recomplauncher-settings-1.3.1.patch` | — | Windows settings persistence and window/display/audio choices |
| 4 | `recomplauncher-settings-1.3.2.patch` | — | Windows borderless-fullscreen default for a fresh launcher-managed config |
| Final | `source-patches/windows-1.1.0-to-1.3.2.patch` | `source-patches/android-1.1.0-to-1.3.0.patch` | One validated cumulative diff against the matching clean base |

The intermediate patch files are retained as release-history records. Some were produced against private intermediate source snapshots and are not a clean, independently replayable stack from the public 1.1.0 archives. The cumulative patches are the tested source of truth; their diffs include the final engine, settings, fullscreen and platform changes in the sequence above.

The framework source changes and the game integration changes are represented in the cumulative Windows patch. Android's cumulative patch includes its native runtime entry, Gradle/CMake wiring, SaveDoor, identity, and achievement integration. Windows CMake builds `NHL98Recomp`; Android Gradle builds the `io.edremix.nhl98` application. The Android release build uses the existing private signing environment variables (`NHL98_KEYSTORE`, `NHL98_STORE_PASSWORD`, `NHL98_KEY_ALIAS`, `NHL98_KEY_PASSWORD`) and never stores signing material in the source tree.

## Build prerequisites

- Windows: PowerShell 7 or Windows PowerShell, Git, CMake 3.20+, Ninja, LLVM-MinGW matching the existing `build-local.ps1`, SDL3 development files, and Python for framework-generated build helpers.
- Android: JDK 17, Android SDK platform 34, NDK 26.3.11579264, CMake 3.22.1, Gradle 8.7, SDL3 source, and Git. Set `SDL3_SOURCE_DIR` to SDL3 source. Set `ANDROID_SDK_ROOT` (or `ANDROID_HOME`) to the SDK root. `GRADLE_HOME` may point to a Gradle 8.7 installation; otherwise `gradle` must be on PATH.

Example:

```powershell
./scripts/build-source-windows.ps1 -BaseArchive .\NHL98-Windows-1.1.0-Source-ROM-free.zip -WorkRoot C:\nhl98-build\windows -ToolsRoot C:\dev\nhl98-tools
./scripts/build-source-android.ps1 -BaseArchive .\NHL98-Android-1.1.0-Source-ROM-free.zip -WorkRoot C:\nhl98-build\android
```

`-Clean` removes only the named work directory before extraction. `-BuildDebug` is available for Android when private release signing keys are unavailable. The default Android release build preserves the project's private signing behavior.

## ROM-free RecompLauncher packaging

After the Windows build, package the executable with the repository's explicit allowlist:

```powershell
python .\scripts\package_recomplauncher.py --payload .\build\windows\source\build --output .\dist --version 1.3.2
```

The package script includes only the executable and approved metadata; it excludes ROMs, saves, config, SDK checkouts, local properties, and signing files. For Android, use the generated APK directly; do not bundle a ROM (`-PbundleRom=false`).

## Acceptance checks

Run `scripts/check-source-patches.ps1` against both base archives for hash verification and clean patch checks. The Windows build script runs the achievement smoke executable after compilation. Android build verification checks the output package id/version and performs an APK signature verification when `apksigner` is available. Interactive borderless/fullscreen and display-setting checks still require launching each built app on its target platform; these are not inferred from a successful compile.