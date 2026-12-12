# Runtime integration and packaging

This public repository distributes runtime binaries and documentation. The full local SNESRecomp build trees and ROM-derived generated files are not uploaded. The patches here contain only the launcher integration changes against the corresponding source archives of release 1.1.0.

Windows maintainer build: apply `recomplauncher-runtime.patch` at the NHL98 source root (`git apply --check --ignore-space-change` first; use `git apply --ignore-space-change` for archives with CRLF line endings). Build the existing NHL98Recomp CMake target with the pinned framework/toolchain and your own local generated tree. Shared host path/cache/key-binding changes take effect only when RECOMPLAUNCHER_DATA is set. The launcher-managed updater/input/strict-check changes require RECOMPLAUNCHER=1. No gameplay or file-format changes are made.

Android: apply `recomplauncher-android.patch` at its source root and copy RecompSaveDoor.java unchanged to android/app/src/main/java/com/recomplauncher/savedoor/RecompSaveDoor.java. The manifest declares only the save folders and launcher query. Build with `-PbundleRom=false` and the existing private release signing key. Never commit signing material. Keep applicationId io.edremix.nhl98; versionCode is 7.

Package the built Windows payload:

```sh
python scripts/package_recomplauncher.py --payload /path/to/built-payload --output /path/to/release --version 1.2.0
```

The payload folder contains NHL98Recomp.exe and optionally nhl98.ico. The script always includes the repository's root profile, README, documentation and licenses. Its explicit allowlist excludes ROMs, saves, config, signing keys, SDKs and installer programs. Release name: NHL98-1.2.0-Windows-x64.zip. Do not upload an installer as the launcher build. Upload the APK itself as NHL98-1.2.0-Android-arm64.apk, never in a ZIP. Keep Linux/macOS absent until actual builds exist and have been tested.

Validate the profile with a Draft-07 JSON Schema validator and the current upstream docs/recomplauncher.schema.json. Run tests/recomplauncher_smoke.py with --exe, --rom (your own copy), and a new --work directory. Add the extracted ZIP as a local build in the launcher for final interactive verification.

## Release 1.3.0 achievements

Apply the cumulative 1.3.0 achievement patches after the base launcher integration below; see [achievement build instructions](achievements/README.md). Current Android version code is 9.
