# Windows 1.3.1 validation

The Windows executable and ROM-free installer/portable ZIP built successfully. Installer checks passed for missing and incorrect ROM rejection, valid ROM import into a custom folder, reinstall preservation and game startup. The final uninstall-retention check returned a failure and is not claimed as passed.

The config writer now serializes `WindowSize` and `IgnoreAspectRatio` alongside fullscreen, so launcher-selected display values survive host config writes. A direct interactive RecompLauncher run on a user display remains to be confirmed. No new Android binary is part of 1.3.1.
