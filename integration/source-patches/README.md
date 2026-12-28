# Clean build chain

The public source now contains the complete project-owned Windows and Android
build inputs in `project-source/`. It does not contain generated game code,
ROMs, saves, local ROM paths, executables, or APKs. A maintainer supplies their
own exact NHL 98 USA ROM revision when building. The build script verifies its
SHA-256 and writes generated files only below `WorkRoot`.

## Public pinned inputs

| Component | Exact revision | Purpose |
| --- | --- | --- |
| SNESRecomp | `ccfc12996df05ee0ffab7cdd82b1e1d78c64481c` | Generator and runtime base |
| SNESRecomp `recomp-net` submodule | `7a4d330ecf995b881d167234da3c0b01675fd512` | Framework dependency |
| SNESRecomp `rbengine` submodule | `2a03e73693acee0fb78076ea058642c931bef12e` | Framework dependency |
| RecompAchievements | `3b95f14d195a56e24cc12608d52b408398bd561a` | Achievement SDK |
| SDL3 for Android | `8e37db5e797b6167f3a00d697d816a684bd259c7` (`release-3.4.10`) | Android native build |

SNESRecomp's public source tree is the basis for
[`snesrecomp-ccfc1299-to-nhl98.patch`](snesrecomp-ccfc1299-to-nhl98.patch),
SHA-256 `0B184A5DF7F29299C7F4CB0C70BB49F108E6CA9B0BD4F4566060B0F67F97DC4C`.
The 15-file patch is a framework overlay for RecompLauncher startup, display settings,
borderless fullscreen, and runtime behavior. It changes 14 framework files and
contains no `src/gen` files. Its parent commit is the full SNESRecomp SHA above.

## Build from a clean checkout

Use PowerShell 7 or Windows PowerShell, Git, Python 3.11+, Rust 1.85+, CMake,
and the platform toolchain. The ROM stays outside both the Git checkout and
build workspace.

```powershell
./scripts/build-from-rom.ps1 -Platform Windows `
  -RomPath 'D:\ROMs\NHL 98 (USA).sfc' `
  -WorkRoot 'D:\NHL98Build\windows'

./scripts/build-from-rom.ps1 -Platform Android `
  -RomPath 'D:\ROMs\NHL 98 (USA).sfc' `
  -WorkRoot 'D:\NHL98Build\android' -BuildDebug
```

Android requires JDK 17, Android SDK platform 34, NDK 26.3.11579264, Gradle
8.7, CMake 3.22.1 and the pinned SDL3 checkout (the script fetches it). A
release-signed APK also requires the private `NHL98_KEYSTORE`,
`NHL98_STORE_PASSWORD`, `NHL98_KEY_ALIAS` and `NHL98_KEY_PASSWORD` environment
variables. Use `-BuildDebug` for local checks without signing material.

The script creates a separate source copy under `WorkRoot`, fetches the exact
framework and achievement commits, applies the framework patch, regenerates
`src/gen` from the supplied ROM, then builds. Do not copy `WorkRoot/project/src/gen`
or the ROM into Git. A new WorkRoot is required for every run.

## Source package checks

`python scripts/package_source_kit.py --output <zip>` packages the project
source, patch, pins, licenses, and build scripts. It rejects ROM/save/signing
files, generated C, binaries, APKs and machine-local ROM paths. The old 1.1.0
source archives and their cumulative patches remain documented below for
historical provenance only; those archives include generated C and are not
inputs to this build path.

| Historical input | SHA-256 | Old cumulative patch SHA-256 |
| --- | --- | --- |
| Windows 1.1.0 source archive | `CEB362D925374CD9E38FFF91D30D9B36827881F42E74017FFE0DBDB161DDED57` | `05246EBCFE2A51B9C514F324038D44A11926557B198E44A21C41FD6AB803F9DA` |
| Android 1.1.0 source archive | `EB8A2964D1AB08F9CBF8B654EF9036B55150F88F69493CBC5773B8C891BB92C4` | `2DBFD9C329A064BFF52B09A960793F6E153ABEA95DB38F073799977C2ABAB26A` |

The earlier chain records historical changes: initial RecompLauncher/runtime
integration, RecompAchievements event wiring, Windows settings persistence,
and the borderless-fullscreen default. These are already represented by the
normal project source and the pinned framework overlay; do not stack the old
patches on top.
