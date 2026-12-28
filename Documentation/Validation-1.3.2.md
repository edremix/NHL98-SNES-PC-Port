# Windows 1.3.2 validation

The pinned Windows and Android ROM-free 1.1.0 archives matched their documented SHA-256 values, and both cumulative patches passed `git apply --check` from fresh extractions. The exact SNESRecomp and RecompAchievements pins were verified.

The Windows source was rebuilt from the fresh patched tree with CMake/Ninja. The achievement executable passed all 364 checks. The RecompLauncher smoke test passed managed first start, repeat start, wrong-ROM rejection, missing/relative data paths and the standalone path. A ROM-free RecompLauncher ZIP was regenerated from that executable and inspected by the packaging script.

The fresh 1.3.2 executable was also launched with the user's own ROM in an isolated work directory. Its log reported fullscreen enabled and a 5120x1440 window; the live window filled the ultrawide display without decorations and used the selected stretched picture mode. The test did not touch the user's existing game installation or saves.

The Android source also built from a fresh patched tree as a ROM-free ARM64 debug APK with Gradle 8.7, NDK 26.3.11579264 and CMake 3.22.1. Manifest checks reported `io.edremix.nhl98`, version 1.3.0/code 9, and the APK passed signature verification with no ROM/save entries. The official API 34 extension 12 platform archive was used for this local compileSdk 34 check because the current Android repository index no longer offers the original base-platform archive. No physical Android device was available for a runtime test.

Two limits remain: the Windows window title and PE version resource still say 1.3.1, although the build/runtime reports 1.3.2; and a release-signed Android APK cannot be recreated here because the private signing environment variables are absent. The existing signed Android 1.3.0 release was not changed.
