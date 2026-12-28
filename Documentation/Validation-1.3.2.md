# Windows 1.3.2 validation

The pinned Windows and Android ROM-free 1.1.0 archives matched their documented SHA-256 values, and both cumulative patches passed `git apply --check` from fresh extractions. The exact SNESRecomp and RecompAchievements pins were verified.

The Windows source was rebuilt from the fresh patched tree with CMake/Ninja. The achievement executable passed all 364 checks. The RecompLauncher smoke test passed managed first start, repeat start, wrong-ROM rejection, missing/relative data paths and the standalone path. A ROM-free RecompLauncher ZIP was regenerated and inspected: it includes the executable, launcher manifest, icon, achievement metadata and documentation, and has no ROM, save or signing files.

The fresh Windows executable now reports the matching 1.3.2 window title, FileVersion and ProductVersion. It was built from the corrected cumulative patch and its metadata was inspected after linking. Inno Setup also rebuilt the no-ROM installer with version resource 1.3.2.0; it uses the corrected executable and asks for the user-owned ROM at install time. Fullscreen at 5120x1440 was previously live-checked on this host from the same source; this metadata correction does not change rendering or display behavior.

The new public-source build chain regenerated the game-specific translation units locally and built the Windows executable; all 364 achievement smoke checks passed. Those generated files stayed in the external work directory and are not part of this source tree.

The Android source-generation stage also passed in a fresh external work directory. The Android Gradle build was attempted with Gradle 8.7, JDK 17, NDK 26.3.11579264 and CMake 3.22.1, but did not complete: Google Maven dependency retrieval failed with a Java PKIX certificate-chain error while fetching AAPT2. No new APK was produced from this chain. No physical Android device test was run. The previously published signed Android 1.3.0 release is separate; creating another release-signed APK also requires the private signing environment/keystore.

## Explicitly not tested

- No fresh interactive installer run, in-place upgrade, uninstall/reinstall, or installer rollback was tested. Inno Setup compilation and version-resource inspection passed; they do not prove the full install/update flow.
- The Windows launcher was not freshly re-tested against every display mode and every settings persistence path after this metadata-only correction. The 5120x1440 borderless live check was performed previously from the same rendering/settings source.
- No Android device gameplay, audio-transition, or update/install test was run. The Android result above is a local debug build and package inspection, not a device runtime test.
- No Android APK package inspection or runtime test was possible because Gradle dependency resolution failed before packaging.
