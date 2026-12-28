# RecompLauncher integration and reproducible builds

This repository contains the project-owned source and complete local build chain for the published Windows 1.3.2 and Android 1.3.0 implementations. The Git tree contains neither a ROM nor generated `src/gen` game code.

See [source provenance and licensing status](PROVENANCE-AND-LICENSES.md) for immutable upstream links, patch hashes, redistribution boundaries, and open license questions. The source and generated game code are not represented as rights-cleared.

Start with [the clean source build guide](source-patches/README.md). The build script checks a user's local ROM, fetches the pinned public framework sources and applies our framework overlay, generates `src/gen` only under the caller's work directory, then builds there. The source-kit packager rejects ROMs, generated source, compiled binaries and machine-specific ROM paths.

## Build entry points

- Windows and Android from a clean Git checkout: `scripts/build-from-rom.ps1 -Platform Windows|Android -RomPath ... -WorkRoot ...`. It pins SNESRecomp, both framework submodules, RecompAchievements, and SDL3, then builds copied project sources in `WorkRoot`.
- Source-only packaging: `scripts/package_source_kit.py --output <zip>` creates a ZIP of the public project source and build chain and fails if a ROM, generated `src/gen`, executable, APK, DLL, save, signing file or local `rom.cfg` is present.
- Historical archive verification: `scripts/check-source-patches.ps1` verifies old 1.1.0 archive hashes and cumulative release patches for provenance. Those archives are not inputs to the new public build chain.
- Windows RecompLauncher packaging: `scripts/package_recomplauncher.py` packages a built payload with an allowlist and excludes ROMs, saves, config, SDK checkouts, and signing files.

## ROM and release policy

The build requires the exact user-supplied NHL 98 USA ROM revision and verifies its SHA-256. It copies no ROM into the Git checkout or source kit. SNESRecomp-generated C is created only under the caller's ignored, local work directory and is omitted from all source packages. Android packaging uses `-PbundleRom=false`. Never publish the ROM, generated `src/gen`, private signing files or a local `rom.cfg`.

## Legacy patch files

`recomplauncher-runtime.patch`, `recomplauncher-android.patch`, individual achievement/settings patches, and the 1.1.0 archive patches are historical records. The public build chain starts with `project-source/` and the single framework patch pinned in `project-source/framework_pins.txt`.
