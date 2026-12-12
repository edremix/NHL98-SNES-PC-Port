"""Integration checks; supply your own ROM. All generated files stay in --work."""
from pathlib import Path
import argparse,subprocess,os,shutil,json,hashlib

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',type=Path,required=True);p.add_argument('--rom',type=Path,required=True);p.add_argument('--work',type=Path,required=True)
 a=p.parse_args();exe=a.exe.resolve();rom=a.rom.resolve();qa=a.work.resolve();qa.mkdir(parents=True,exist_ok=False)
 install=qa/'install';install.mkdir();shutil.copy2(exe,install/'NHL98Recomp.exe');exe=install/'NHL98Recomp.exe'
 data=install/'recompdata';data.mkdir();other=qa/'unrelated working directory';other.mkdir();results=[]
 config=data/'config.ini';config.write_text('[Graphics]\nOutputMethod=SDL-Software\nNewRenderer=0\nPixelFilter=None\nLinearFiltering=0\nWindowSize=1024x768\n[General]\nDisableFrameDelay=1\n')
 env=os.environ.copy();env.update(SDL_VIDEODRIVER='dummy',SDL_AUDIODRIVER='dummy',SNESRECOMP_RUN_FRAMES='4',RECOMPLAUNCHER='1',RECOMPLAUNCHER_DATA=str(data))
 def run(label,args,environment,expect=0):
  log=qa/(label+'.txt')
  with log.open('w') as f:process=subprocess.run([str(exe),*args],cwd=other,env=environment,stdout=f,stderr=subprocess.STDOUT,timeout=25)
  assert process.returncode==expect,(label,process.returncode,log.read_text()[-2000:]);results.append(label);return log.read_text()
 args=['--no-launcher','--rom',str(rom),'--config',str(config)]
 log=run('managed-first',args,env);assert 'first frame simulated' in log
 assert (data/'keybinds.ini').exists() and (data/'rom.cfg').exists() and (data/'last_run_report.json').exists() and (data/'session.log').exists()
 assert (data/'mods/preloaded/packages').is_dir()
 assert not (install/'config.ini').exists() and not (install/'keybinds.ini').exists() and not (install/'rom.cfg').exists()
 assert list(other.iterdir())==[]
 # An update reuses the player's data and keeps a previous session log.
 before=(data/'keybinds.ini').read_bytes();config.write_text(config.read_text().replace('1024x768','1280x720'))
 run('managed-repeat',args,env);assert '1280x720' in config.read_text() and (data/'keybinds.ini').read_bytes()==before
 assert (data/'session.previous.log').exists()
 wrong=qa/'wrong.sfc';wrong.write_bytes(bytes(2097152));wrongargs=['--no-launcher','--rom',str(wrong),'--config',str(config)]
 run('wrong-rom',wrongargs,env,1)
 bad=env.copy();bad['RECOMPLAUNCHER_DATA']=str(qa/'missing data folder');run('missing-data',args,bad,2)
 bad['RECOMPLAUNCHER_DATA']='relative-folder';run('relative-data',args,bad,2);assert list(other.iterdir())==[]
 # No launcher-specific flags or environment: the old standalone path still works.
 standalone=qa/'standalone';standalone.mkdir();shutil.copy2(exe,standalone/'NHL98Recomp.exe');(standalone/'rom.cfg').write_text(str(rom)+'\n')
 plain=env.copy();plain.pop('RECOMPLAUNCHER');plain.pop('RECOMPLAUNCHER_DATA')
 with (qa/'standalone.txt').open('w') as f:process=subprocess.run([str(standalone/'NHL98Recomp.exe')],cwd=other,env=plain,stdout=f,stderr=subprocess.STDOUT,timeout=25)
 assert process.returncode==0 and (standalone/'config.ini').exists() and (standalone/'keybinds.ini').exists()
 results.append('standalone-no-arguments')
 (qa/'results.json').write_text(json.dumps({'passed':results,'physical_device_tested':False},indent=2));print('PASS:',', '.join(results))

if __name__=='__main__':main()
