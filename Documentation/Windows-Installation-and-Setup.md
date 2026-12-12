# NHL 98 SNES PC-Port by edremix

Windows Installation and Setup - Release 1.3.0

## Installation

Use Windows x64. Run Setup-Without-ROM and select your original NHL 98 (USA) SNES ROM during installation. The installer checks its exact SHA-256. Patched or different regional ROMs are rejected.

## Choose your folder

The destination page is always shown. Click Browse to change the installation folder. A registered previous installation supplies the default location. Install in a writable folder. Launch NHL 98 from its shortcut after installation.

## Updates and saved games

For an update in the same folder, saves and existing configuration are retained. Before changing folders, close the game and keep a separate copy of the old saves folder. On Import existing saved games, enable import and select the previous installation or its saves folder. The old source folder is kept unchanged.

## Resolve conflicts

Keep installed saves is the default: conflicting incoming files are retained under Migration-Backups/not-imported. Use imported saves replaces matching names after backing up installed files under Migration-Backups/previous. New and nonconflicting save files are copied. Identical files are skipped. A migration-report.txt records the result. Migration protects each file; it is not a transaction across the complete save set.

## Setup and display

The original graphics remain unfiltered. Use the supplied Display presets for the desired resolution, up to 5120 x 1440. Wider filled modes stretch the original image; they do not reveal additional playing field. Existing settings are retained during an in-place update. Moving saves does not copy old configuration or ROM files.

## Backup and uninstall

Close the game before copying saves. Back up the saves folder and Migration-Backups to another location. Uninstall retains these files and the integrated ROM; keep your own external backup before removing folders manually.

## Version and checks

Release 1.3.0 includes eleven original RecompAchievements events and the official SDK. ROM rejection/import, custom-folder installation, update preservation, game startup and uninstall data retention passed. Earlier migration conflict tests remain documented in release history. Online account awards need hosted-set approval. This is an unofficial SNESRecomp hybrid.
