# Source provenance and licensing status

This is a provenance record, not a legal clearance opinion.

## Public upstream inputs

| Input | Full revision / pin | Source |
| --- | --- | --- |
| SNESRecomp framework | `ccfc12996df05ee0ffab7cdd82b1e1d78c64481c` | [source tree](https://github.com/RetroPortingToolKit/snesrecomp/tree/ccfc12996df05ee0ffab7cdd82b1e1d78c64481c), [PolyForm license](https://github.com/RetroPortingToolKit/snesrecomp/blob/ccfc12996df05ee0ffab7cdd82b1e1d78c64481c/LICENSE), [additional permissions](https://github.com/RetroPortingToolKit/snesrecomp/blob/ccfc12996df05ee0ffab7cdd82b1e1d78c64481c/PERMISSIONS.md) |
| RecompAchievements SDK | `3b95f14d195a56e24cc12608d52b408398bd561a` | [source tree](https://github.com/elripalda/RecompAchievements/tree/3b95f14d195a56e24cc12608d52b408398bd561a) |
| RecompLauncher SaveDoor copied into Android integration | `0ed72bb1827c3217542b5a9f3fdb5f2317ded29a`; source blob `c71fbfd56d7266f860ca4e1fd6105179a85aa194` | [source](https://github.com/elripalda/RecompLauncher/blob/0ed72bb1827c3217542b5a9f3fdb5f2317ded29a/docs/android/RecompSaveDoor.java), [GPL license](https://github.com/elripalda/RecompLauncher/blob/0ed72bb1827c3217542b5a9f3fdb5f2317ded29a/LICENSE) |

## NHL 98 source bases and patch chain

The clean public build project is the normal source tree under
[`project-source/`](../project-source/). It contains host, Android, achievement,
and build configuration files, but no `src/gen`, ROM, save file, or private
signing data. The build script clones the framework pins in
`project-source/framework_pins.txt`, applies the framework overlay, copies this
project into a local work directory, and generates `src/gen` there from the
user-supplied ROM. The generated tree stays outside Git.

The framework overlay targets SNESRecomp
`ccfc12996df05ee0ffab7cdd82b1e1d78c64481c` and has SHA-256
`0B184A5DF7F29299C7F4CB0C70BB49F108E6CA9B0BD4F4566060B0F67F97DC4C`.
Its 15-file diff contains the title's host/runtime engine changes and no
generated translation units. The pinned framework submodule commits are listed
in `project-source/framework_pins.txt`.

The 1.1.0 ROM-free source archives are pinned by SHA-256 in
[`source-patches/README.md`](source-patches/README.md). Apply each cumulative
patch directly to its matching archive; do not stack the legacy intermediate
patches. Patch SHA-256 values:

| Target | Patch | SHA-256 |
| --- | --- | --- |
| Windows 1.1.0 → 1.3.2 | `source-patches/windows-1.1.0-to-1.3.2.patch` | `05246EBCFE2A51B9C514F324038D44A11926557B198E44A21C41FD6AB803F9DA` |
| Android 1.1.0 → 1.3.0 | `source-patches/android-1.1.0-to-1.3.0.patch` | `2DBFD9C329A064BFF52B09A960793F6E153ABEA95DB38F073799977C2ABAB26A` |

The Windows 1.3.2 version-fix build recipe and corrected patch were reviewed at branch commit [`ea7a750925c589277a84cdcbc2b5d75f9e6707e7`](https://github.com/edremix/NHL98-SNES-PC-Port/commit/ea7a750925c589277a84cdcbc2b5d75f9e6707e7). The `v1.3.2` release tag itself points to [`3d8297f859125ba32be1a28a14e739434f206d7d`](https://github.com/edremix/NHL98-SNES-PC-Port/commit/3d8297f859125ba32be1a28a14e739434f206d7d); the corrected files were added as release assets without moving the tag. The original Android 1.3.0 tag points to [`472320b0bc0d899ab971964f58efad032c72479a`](https://github.com/edremix/NHL98-SNES-PC-Port/commit/472320b0bc0d899ab971964f58efad032c72479a). The current `main` branch is [`1b5e775795a804de51cba435006b934451b22ea1`](https://github.com/edremix/NHL98-SNES-PC-Port/commit/1b5e775795a804de51cba435006b934451b22ea1); it does not contain the corrected source-branch commit.

## Included material and remaining rights questions

- The new clean source tree and framework patch do not include ROM bytes, save
  dumps, generated `src/gen` files, signing keys, or machine-specific absolute
  paths. The two historical 1.1.0 source archives still contain generated C;
  they are retained only for old patch provenance checks, not in the new source
  kit or build flow.
- The patches do include game-specific derived constants, including achievement
  memory addresses and ROM identity values.
- No evidence here establishes permission to redistribute generated NHL 98 C
  source, the original game, EA/NHL/NHLPA marks, or original artwork. ROM-free
  does not establish those rights. Rights-holder or qualified legal review
  remains open before these source archives or generated game code can be
  described as rights-cleared for public redistribution.

## License and notice gaps

- There is no root `LICENSE` for project-authored code and build scripts. No
  project license is inferred; the owner must choose one before claiming reuse
  rights for those files.
- Android `RecompSaveDoor.java` is copied from RecompLauncher. Its upstream
  license is GPLv3. Compatibility and notice review for the Android app remains
  open; do not claim complete third-party notice compliance until reviewed.
- SNESRecomp uses PolyForm Noncommercial 1.0.0 plus the upstream additional
  permissions. Those permissions do not grant rights to the game or derived
  game source. The upstream permission file is linked above.
- RecompAchievements and its included dependencies have license files in
  `licenses/`. This inventory is not a full legal review of every pinned file.

## Review result

The new source build is pinned and replayable, and its source-kit packaging
checks reject ROM/save/signing files and generated code. Licensing and
provenance clearance remain
incomplete for the reasons above. Do not describe the project as fully
rights-cleared until those questions are resolved.

The release assets currently published under `v1.3.2` are mapped in the GitHub
release metadata to their recorded asset SHA-256 values. The `version-fix`
source-kit asset predates this local provenance-document change, so this new
record is not yet part of that published ZIP. Android 1.3.0 remains the signed
artifact built for its original tag; this workspace rebuilt only a debug APK,
so no newly signed Android binary is mapped to the current source patch.
