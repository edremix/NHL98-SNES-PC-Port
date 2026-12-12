# RecompLauncher setup

Install the Windows x64 portable ZIP, or add its extracted folder as a local build in RecompLauncher Developer tools. The installer EXE from 1.1.0 is a legacy standalone download and cannot be installed by RecompLauncher.

Select your original NHL 98 (USA) SNES ROM in Easy Setup. Only `.sfc` and `.smc` files are declared. A 512-byte copier header is supported by the runtime. Extract ZIP files first. The verified dump entry is the unheadered USA image, 2097152 bytes, CRC32 03cad2d2, from this project's rom_identity.txt. The runtime verifies the full identity and refuses wrong ROMs when managed.

Play runs NHL98Recomp.exe directly with its existing --no-launcher, --rom and --config flags. No preparation program, downloads, copying of game content or local compilation is needed. The input ROM is read at each launch.

Settings: window/fullscreen, window size up to 5120 x 1440, Original 4:3 or Fill (stretched), audio enabled and volume. These are output options; the original artwork and playing field remain unchanged.

Data: settings, keys, saves, ROM-path cache, mod packages, session logs and crash reports live under the launcher-created RECOMPLAUNCHER_DATA (normally recompdata). Config and key bindings are generated on first use and are not shipped in the ZIP, so updates cannot overwrite them. Saves declares only saves/config/key bindings; ROMs and logs are excluded. Open Mods Folder points to the catalog's actual packages folder.

Android: install the ARM64 release APK directly. It still uses Android's document picker for your ROM. Its save door lets only the officially signed RecompLauncher access `{external}/saves` and the internal fallback `{files}/saves` while the game is closed. No ROM/settings directory is exposed; no storage or network permission is added. Phone saves are separate from PC saves. Manual ZIP export/import remains available. Physical-device launcher/save-door and cloud-save checks have not been performed.

Standalone: without launcher environment variables, existing startup, graphics and data locations are retained. The Windows ZIP does not move old saves. Back up or restore through the launcher explicitly when changing installations. Linux, Proton, Steam Deck, macOS and Android TV are not qualified by the Windows tests.
