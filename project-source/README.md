# NHL 98 Recomp source project

This source tree contains the project-owned Windows and Android code,
configuration, and build inputs for NHL 98 1.3.2 / 1.3.0. It contains no ROM
and no generated `src/gen` code. The required generated translation units are
created locally from a user-supplied ROM in a separate build workspace.

From the repository root, run one of these commands with an unmodified NHL 98
USA `.sfc` or `.smc` file that matches the identity in `rom_identity.txt`:

```powershell
./scripts/build-from-rom.ps1 -Platform Windows -RomPath 'D:\ROMs\NHL 98 (USA).sfc' -WorkRoot 'D:\NHL98Build\windows'
./scripts/build-from-rom.ps1 -Platform Android -RomPath 'D:\ROMs\NHL 98 (USA).sfc' -WorkRoot 'D:\NHL98Build\android' -BuildDebug
```

The build script checks the ROM SHA-256, fetches every framework revision from
`framework_pins.txt`, applies the public SNESRecomp overlay, creates `src/gen`
only under `WorkRoot`, and builds there. It never writes generated files or
the ROM back into this source checkout. Release signing keys are required for
an Android release APK; use `-BuildDebug` for a local unsigned/debug build.

See [`../integration/source-patches/README.md`](../integration/source-patches/README.md)
for the pinned source chain, licenses, and validation status.
