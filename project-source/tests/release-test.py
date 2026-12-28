from pathlib import Path
import subprocess,os,shutil,json,array,math,sys
from PIL import Image
import numpy as np
r=Path.cwd();w=r/'work';base=w/'qa-nhl10';base.mkdir(exist_ok=True)
exe=w/'nhl98-release-1.0-build/NHL98Recomp.exe';rom=next((r.parent/'snes').glob('NHL*'))
case=sys.argv[1]
d=base/case;d.mkdir(exist_ok=True);shutil.copy2(exe,d/exe.name);(d/'rom.cfg').write_text(str(rom)+'\n')
cfg=(w/'nhl98-release-1.0-source/config.ini').read_text()
env=os.environ.copy();env.update(SDL_VIDEODRIVER='dummy',SDL_AUDIODRIVER='dummy')
args=[str(d/exe.name),'--no-launcher']
if case=='cold':
 cfg=cfg.replace('DisableFrameDelay=0','DisableFrameDelay=1')
 shutil.copy2(w/'qualification.txt',d/'route.txt')
 args+=['--script',str(d/'route.txt')]
 env.update(SNESRECOMP_DUMP_DIR=str(d),SNESRECOMP_RUN_FRAMES='20000')
elif case=='match-audio':
 shutil.copy2(w/'qa-runtime-state/saves/save6.sav',d/'resume.sav')
 args+=['--resume-state',str(d/'resume.sav')]
 env.update(SDL_AUDIODRIVER='disk',SDL_AUDIO_DISK_OUTPUT_FILE=str(d/'audio.raw'),SNESRECOMP_RUN_FRAMES='302',SNESRECOMP_HD_SCREENSHOT=str(d/'texture.ppm'),SNESRECOMP_HD_SCREENSHOT_FRAME='120',SNESRECOMP_SCREENSHOT=str(d/'native.ppm'),SNESRECOMP_SCREENSHOT_FRAME='120')
elif case=='defaults':
 env['SNESRECOMP_RUN_FRAMES']='3'
else:raise ValueError(case)
if case!='defaults':(d/'config.ini').write_text(cfg)
with (d/'run.log').open('w') as f:p=subprocess.run(args,cwd=d,env=env,stdout=f,stderr=subprocess.STDOUT,timeout=360)
assert p.returncode==0,(case,p.returncode,(d/'run.log').read_text()[-3000:])
result={'case':case,'exit_code':p.returncode}
if case=='match-audio':
 samples=array.array('h');samples.frombytes((d/'audio.raw').read_bytes());assert any(samples)
 native=Image.open(d/'native.ppm');texture=Image.open(d/'texture.ppm')
 assert native.size==texture.size==(256,224)
 assert np.array_equal(np.array(native),np.array(texture))
 texture.save(d/'Originalgrafik.png')
 result.update(frames=302,PCM_samples=len(samples),PCM_nonzero=sum(x!=0 for x in samples),PCM_peak=max(abs(x) for x in samples),texture_size=texture.size,unfiltered_pixels_equal=True)
elif case=='defaults':
 generated=(d/'config.ini').read_text()
 for line in ['PixelFilter=None','WindowSize=1024x768','Widescreen=0','DisplayAspect=4:3']:assert line in generated,line
 result['default_config_verified']=True
else:
 assert list((d/'saves').glob('save6.sav')),'final save missing'
 result['final_state_saved']=True
 result['captures']=[p.name for p in d.glob('*.fb.bmp')]
(d/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result),flush=True)
