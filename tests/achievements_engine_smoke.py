"""Offline, deliberately scripted full-engine achievement fixture (Casual).

No copyrighted test data is shipped. Supply your own verified USA ROM.
The fixture modifies scores and clock to exercise all regulation transitions;
this is an integration check, not an unassisted gameplay qualification.
"""
import argparse,json,os,shutil,subprocess
from pathlib import Path

def main():
 p=argparse.ArgumentParser(description=__doc__)
 for name in ['exe','rom','work']:p.add_argument('--'+name,type=Path,required=True)
 a=p.parse_args();qa=a.work.resolve();qa.mkdir(parents=True,exist_ok=False)
 repo=Path(__file__).resolve().parents[1];exe=qa/'NHL98Recomp.exe';shutil.copy2(a.exe,exe)
 cfg=qa/'config.ini';cfg.write_text('[Graphics]\nOutputMethod=SDL-Software\nNewRenderer=0\nPixelFilter=None\nLinearFiltering=0\n[General]\nDisableFrameDelay=1\nAutosave=0\n')
 env=os.environ.copy()
 for key in ['RL_SESSION','RECOMPLAUNCHER','RECOMPLAUNCHER_DATA']:env.pop(key,None)
 env.update(SDL_VIDEODRIVER='dummy',SDL_AUDIODRIVER='dummy',SNESRECOMP_DUMP_DIR=str(qa),RL_ACH_TEST=str(repo/'integration/achievements/nhl98-achievements.json'),RL_ACH_TEST_LOG=str(qa/'achievements.log'))
 with (qa/'run.log').open('w') as f:process=subprocess.run([str(exe),'--no-launcher','--rom',str(a.rom.resolve()),'--config',str(cfg),'--script',str(repo/'tests/fixtures/exhibition_shutout.script')],cwd=qa,env=env,stdout=f,stderr=subprocess.STDOUT,timeout=240)
 assert process.returncode==0
 log=(qa/'achievements.log').read_text();assert 'PROBLEM' not in log and 'Casual (input_script)' in log
 for event in ['nhl98_first_goal','nhl98_first_win','nhl98_shutout_win']:assert log.count('from event "'+event+'"')==1,(event,log)
 word=lambda d,a:int.from_bytes(d[a:a+2],'little')
 periods=[]
 for name in ['game-running','end0','end1','next2']:
  d=(qa/(name+'.wram.bin')).read_bytes();periods.append(word(d,0x1128))
 assert periods==[0,1,2,4]
 d=(qa/'next2.wram.bin').read_bytes();assert word(d,0x12ce)==0 and word(d,0x12d0)==1 and word(d,0x10ce)&0x40
 result={'events':['nhl98_first_goal','nhl98_first_win','nhl98_shutout_win'],'regulation_periods_observed':periods,'classified':'Casual (input_script)','score_and_clock_controlled_fixture':True,'unassisted_playthrough':False,'production_launcher_tested':False}
 (qa/'results.json').write_text(json.dumps(result,indent=2));print('PASS: three SDK events once each, genuine guest regulation transitions and final shutout result, Casual marked')

if __name__=='__main__':main()
