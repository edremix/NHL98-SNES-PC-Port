
# Windows 1.3.2 validation

The pinned Windows and Android ROM-free 1.1.0 archives matched their documented SHA-256 values, and both cumulative patches passed `git apply --check` from fresh extractions. The exact SNESRecomp and RecompAchievements pins were verified.

The Windows source was rebuilt from the fresh patched tree with CMake/Ninja. The achievement executable passed all 364 checks. The RecompLauncher smoke test passed managed first start, repeat start, wrong-ROM rejection, missing/relative data paths and the standalone path. A ROM-free RecompLauncher ZIP was regenerated and inspected: it includes the executable, launcher manifest, icon, achievement metadata and documentation, and has no ROM, save or signing files.

The fresh Windows executable now reports the matching 1.3.2 window title, FileVersion and ProductVersion. It was built from the corrected cumulative patch and its metadata was inspected after linking. Inno Setup also rebuilt the no-ROM installer with version resource 1.3.2.0; it uses the corrected executable and asks for the user-owned ROM at install time. Fullscreen at 5120x1440 was previously live-checked on this host from the same source; this metadata correction does not change rendering or display behavior.

The Android source also built from a fresh patched tree as a ROM-free ARM64 debug APK with Gradle 8.7, NDK 26.3.11579264 and CMake 3.22.1. Manifest checks reported `io.edremix.nhl98`, version 1.3.0/code 9, and the APK passed signature verification with no ROM/save entries. The official API 34 extension 12 platform archive was used for this local compileSdk 34 check because the current Android repository index no longer offers the original base-platform archive. No physical Android device was available for a runtime test. The existing signed Android 1.3.0 release remains valid; creating another release-signed APK requires the private signing environment variables/keystore, which are not present in this workspace.
