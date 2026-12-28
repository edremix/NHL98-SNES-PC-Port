"""Package the public NHL 98 build chain without ROMs or generated game code."""
from __future__ import annotations

import argparse
import hashlib
import zipfile
from pathlib import Path

FORBIDDEN_SUFFIXES = {".sfc", ".smc", ".sav", ".srm", ".jks", ".keystore", ".apk", ".exe", ".dll"}
REQUIRED = (
    "project-source/CMakeLists.txt",
    "project-source/android/CMakeLists.txt",
    "project-source/rom_identity.txt",
    "project-source/recomp/bank00.cfg",
    "project-source/src/main.c",
    "project-source/src/nhl98_achievements.c",
    "scripts/build-from-rom.ps1",
    "integration/source-patches/snesrecomp-ccfc1299-to-nhl98.patch",
)


def sha(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest().upper()


def package(repository: Path, output: Path) -> Path:
    repository = repository.resolve()
    members: dict[str, Path] = {}
    for folder in ("project-source", "licenses"):
        for path in (repository / folder).rglob("*"):
            if path.is_file():
                members[path.relative_to(repository).as_posix()] = path
    for rel in (
        "integration/README.md",
        "integration/PROVENANCE-AND-LICENSES.md",
        "integration/source-patches/README.md",
        "integration/source-patches/snesrecomp-ccfc1299-to-nhl98.patch",
        "scripts/build-from-rom.ps1",
        "scripts/package_source_kit.py",
        "Documentation/Validation-1.3.2.md",
    ):
        path = repository / rel
        if not path.is_file():
            raise FileNotFoundError(path)
        members[rel] = path

    missing = [name for name in REQUIRED if name not in members]
    if missing:
        raise ValueError(f"Required source files missing: {', '.join(missing)}")
    for name in members:
        lower = name.lower()
        if any(lower.endswith(suffix) for suffix in FORBIDDEN_SUFFIXES):
            raise ValueError(f"Forbidden binary/ROM source-kit entry: {name}")
        if "/src/gen/" in f"/{lower}/" or lower.endswith("/rom.cfg"):
            raise ValueError(f"Generated source or machine ROM path found: {name}")

    checksums = "\n".join(f"{sha(path)}  {name}" for name, path in sorted(members.items())) + "\n"
    output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        for name, path in sorted(members.items()):
            archive.write(path, name)
        archive.writestr("SHA256SUMS", checksums)

    with zipfile.ZipFile(output) as archive:
        if archive.testzip() is not None:
            raise ValueError("Source-kit ZIP CRC validation failed.")
        names = archive.namelist()
        if any("/src/gen/" in f"/{name.lower()}/" for name in names):
            raise ValueError("Generated source appeared in source-kit ZIP.")
        if any(any(name.lower().endswith(suffix) for suffix in FORBIDDEN_SUFFIXES) for name in names):
            raise ValueError("Forbidden ROM or binary appeared in source-kit ZIP.")
    return output


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    print(package(root, args.output))
