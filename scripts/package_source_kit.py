"""Build the pinned, ROM-free source kit for Windows 1.3.2 / Android 1.3.0."""
from __future__ import annotations

import argparse
import hashlib
import zipfile
from pathlib import Path

PINS = {
    "NHL98-Windows-1.1.0-Source-ROM-free.zip": "CEB362D925374CD9E38FFF91D30D9B36827881F42E74017FFE0DBDB161DDED57",
    "NHL98-Android-1.1.0-Source-ROM-free.zip": "EB8A2964D1AB08F9CBF8B654EF9036B55150F88F69493CBC5773B8C891BB92C4",
}


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest().upper()


def package(repository: Path, windows: Path, android: Path, output: Path) -> Path:
    sources = {windows.name: windows.resolve(), android.name: android.resolve()}
    if set(sources) != set(PINS):
        raise ValueError("Pass the pinned Windows and Android source archive names.")
    for name, path in sources.items():
        if sha(path) != PINS[name]:
            raise ValueError(f"SHA-256 mismatch for {name}")
        with zipfile.ZipFile(path) as archive:
            names = archive.namelist()
            if any(name.lower().endswith((".sfc", ".smc", ".sav", ".srm", ".jks", ".keystore")) for name in names):
                raise ValueError(f"Forbidden ROM/save/signing file in {name}")
            if any(name.endswith("/rom.cfg") for name in names):
                raise ValueError(f"Local ROM config found in {name}")

    members: dict[str, Path] = {f"source-bases/{name}": path for name, path in sources.items()}
    for rel in (
        "integration/README.md",
        "integration/source-patches/README.md",
        "integration/source-patches/windows-1.1.0-to-1.3.2.patch",
        "integration/source-patches/android-1.1.0-to-1.3.0.patch",
        "scripts/check-source-patches.ps1",
        "scripts/build-source-windows.ps1",
        "scripts/build-source-android.ps1",
        "scripts/package_recomplauncher.py",
        "scripts/package_source_kit.py",
    ):
        path = repository / rel
        if not path.is_file():
            raise FileNotFoundError(path)
        members[rel] = path

    checksums = "\n".join(f"{sha(path)}  {name}" for name, path in sorted(members.items())) + "\n"
    output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        for name, path in sorted(members.items()):
            archive.write(path, name)
        archive.writestr("SHA256SUMS", checksums)
    with zipfile.ZipFile(output) as archive:
        assert archive.testzip() is None
        assert not any(n.lower().endswith((".sfc", ".smc", ".sav", ".srm", ".jks", ".keystore")) for n in archive.namelist())
        assert "source-bases/NHL98-Windows-1.1.0-Source-ROM-free.zip" in archive.namelist()
        assert "source-bases/NHL98-Android-1.1.0-Source-ROM-free.zip" in archive.namelist()
    return output


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--windows-base", type=Path, required=True)
    parser.add_argument("--android-base", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    print(package(repo, args.windows_base, args.android_base, args.output))