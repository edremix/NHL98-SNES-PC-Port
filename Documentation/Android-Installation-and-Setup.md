# NHL 98 SNES PC-Port by edremix

Android Installation and Setup - Release 1.1.0

## Install or update

Requires Android 8.0 or later on an ARM64 device. Install the Without-ROM APK and select your original NHL 98 (USA) SNES ROM. Its exact hash is checked. Allow installation from your chosen file manager when Android requests it. Update the existing app directly; uninstalling or clearing app data removes its private saves.

## Play and display

Tap Play NHL 98 and use landscape orientation. Original 4:3 preserves proportions; Fill screen stretches the original image to fill the display. The playing field itself is unchanged. Controls toggles touch buttons for hardware-controller use. START advances menus; B confirms START GAME. Android Back returns from the game to the launcher.

## Export saved games

Exit the game with Android Back first. In Saved games and backups, tap Export saved games. Choose an external document location in the Android file picker. Keep the resulting ZIP outside the app folder. The ZIP contains recognized save files and a checksum manifest, without the ROM or app settings. No broad storage or network permission is requested.

## Import saved games

Tap Import saved games and choose an exported ZIP. The app validates identity, file paths, sizes and checksums before offering Restore. Confirm to replace matching names; other current saves remain. Current saves are first retained as a rollback ZIP. If writing fails, the app attempts to roll back completed replacements. Keep an external backup before restoring.

## Recover previous saves

After a restore, Export saved games also offers Previous saves before last restore when a rollback backup exists. Export it outside the app, then use Import saved games to restore it if required. Internal rollback files are deleted on uninstall. Save snapshots are tied to the runtime; Windows/Android snapshot interchange is not guaranteed.

## Audio and troubleshooting

Stable is the recommended existing audio profile; Balanced uses a smaller buffer. The accepted Update 4 native game/audio libraries and touch controls are unchanged. If a transition develops audio problems, return to the launcher and use Audio diagnostics, then Copy to inspect or share local counters. Nothing is uploaded automatically.

## Version and checks

Release 1.1.0, Android version code 6, keeps the existing app identity and signing certificate. Save archive round trips, invalid archive rejection and failed-write rollback are tested on the JVM. Release signatures, manifests, ROM inclusion and native-library equality/alignment are checked. The new Android file-picker flow has not been tested on a physical phone. Full-match testing remains with the user. This is an unofficial SNESRecomp hybrid.
