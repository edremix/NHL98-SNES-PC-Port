# Release 1.3.0 validation

- Observer: 368 passing checks, including captured-state cases, both human team sides, both save slots and single-game/best-of-seven series gating.
- Actual Windows game: all eleven events observed in four controlled Casual fixture runs; the guest updated each playoff series-won counter. Fixtures set scores, official goal records, clock and initial playoff progress; this is not an unassisted campaign playthrough.
- SDK named pipe: handshake, listing, memory peek, quiet session, first goal and save-load/Casual markers passed.
- Startup: managed first/repeat, wrong ROM, missing/relative data and standalone checks passed.
- ROM-free Windows installer: missing/wrong ROM rejection, verified import, custom folder, update preservation, game startup and uninstall retention passed. Silent invalid input exits without waiting for a dialog.
- Signed Android ARM64: version 1.3.0/code 9, existing certificate/package, no debug or broad storage permissions, ROM exclusion, SaveDoor/session forwarding and APK/ELF 16 KB alignment passed. SDL audio library remains byte-identical to accepted Update 4.

Hosted-set review/activation, production account unlocks, physical Android testing and unassisted full-campaign qualification remain outstanding. Prior migration and JVM archive tests are historical checks, not newly repeated in this release. No ROM, private snapshots, RAM dumps or signing material are distributed.
