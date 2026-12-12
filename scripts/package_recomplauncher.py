"""Package an already-built, ROM-free Windows payload for RecompLauncher."""
from pathlib import Path
import argparse,hashlib,json,zipfile

def package(payload:Path, repository:Path, output:Path, version:str)->Path:
    payload=payload.resolve();repository=repository.resolve();output.mkdir(parents=True,exist_ok=True)
    executable=payload/'NHL98Recomp.exe'
    if not executable.is_file() or executable.is_symlink():raise ValueError('Missing regular NHL98Recomp.exe')
    profile=repository/'recomplauncher.json';json.loads(profile.read_text(encoding='utf8'))
    # Explicit allowlist: ROMs, saves, config, signing material, setup programs,
    # development trees and local absolute paths are never release inputs.
    files={'NHL98Recomp.exe':executable,'recomplauncher.json':profile,'README.md':repository/'README.md'}
    # Optional original achievement set and maintainer/test guide, never RAM fixtures.
    achievements=repository/'integration/achievements'
    for name in ['nhl98-achievements.json','README.md']:
        if (achievements/name).is_file():files['achievements/'+name]=achievements/name
    for name in ['integration/README.md','integration/achievements/README.md']:
        if (repository/name).is_file():files[name]=repository/name
    if (payload/'nhl98.ico').is_file():files['nhl98.ico']=payload/'nhl98.ico'
    for folder in ['licenses','Documentation']:
        for p in (repository/folder).rglob('*'):
            if p.is_file():
                if p.is_symlink() or p.suffix.lower() not in {'.txt','.md','.pdf',''}:raise ValueError('Unexpected documentation input: '+str(p))
                files[p.relative_to(repository).as_posix()]=p
    name=f'NHL98-{version}-Windows-x64.zip';dest=output/name
    with zipfile.ZipFile(dest,'w',zipfile.ZIP_DEFLATED,compresslevel=9) as archive:
        for name,p in sorted(files.items()):archive.write(p,name)
    with zipfile.ZipFile(dest) as archive:
        assert archive.testzip() is None
        assert 'recomplauncher.json' in archive.namelist() and 'NHL98Recomp.exe' in archive.namelist()
        assert not any(n.lower().endswith(('.sfc','.smc','.sav','.srm','.jks','.keystore')) for n in archive.namelist())
        assert not any(n.startswith('recompdata/') or n in {'config.ini','keybinds.ini','rom.cfg'} for n in archive.namelist())
    checksum=hashlib.sha256(dest.read_bytes()).hexdigest()
    (output/(dest.name+'.sha256')).write_text(checksum+'  '+dest.name+'\n')
    return dest

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--payload',type=Path,required=True,help='Folder with the built NHL98Recomp.exe')
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--version',required=True)
    args=parser.parse_args()
    print(package(args.payload,Path(__file__).resolve().parents[1],args.output,args.version))
