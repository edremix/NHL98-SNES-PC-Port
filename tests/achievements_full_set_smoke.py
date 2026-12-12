from pathlib import Path
import os,subprocess,shutil,json,zlib,sys
import argparse
p=argparse.ArgumentParser(description="Controlled Casual test; requires your own NHL98 USA ROM and pre-match Sharks-away fixture (save2.sav, control.wram.bin, control.sram.bin). No fixtures are distributed.")
p.add_argument('--exe',type=Path,required=True);p.add_argument('--rom',type=Path,required=True);p.add_argument('--fixture',type=Path,required=True);p.add_argument('--output',type=Path,required=True)
a=p.parse_args();root=a.output.resolve();root.mkdir(parents=True,exist_ok=True);exe=a.exe.resolve();listing=Path(__file__).resolve().parents[1]/'integration/achievements/nhl98-achievements.json'

def run(label,seed,script):
 q=root/label;q.mkdir(exist_ok=False);shutil.copy2(exe,q/exe.name);(q/'resume.sav').write_bytes(seed)
 (q/'script.txt').write_text(script);(q/'config.ini').write_text('[Graphics]\nOutputMethod=SDL-Software\nNewRenderer=0\n[General]\nDisableFrameDelay=1\nAutosave=0\n')
 e=os.environ.copy();e.update(NHL98_ACH_DIAGNOSTICS='1',SDL_VIDEODRIVER='dummy',SDL_AUDIODRIVER='dummy',RL_ACH_TEST=str(listing.resolve()),RL_ACH_TEST_LOG=str(q.resolve()/'achievements.log'),SNESRECOMP_DUMP_DIR=str(q.resolve()))
 for key in ['RL_SESSION','RECOMPLAUNCHER','RECOMPLAUNCHER_DATA']:e.pop(key,None)
 with (q/'run.log').open('w') as f:p=subprocess.run([str((q/exe.name).resolve()),'--no-launcher','--rom',str(a.rom.resolve()),'--config',str(q.resolve()/'config.ini'),'--resume-state',str(q.resolve()/'resume.sav'),'--script',str(q.resolve()/'script.txt')],cwd=q,env=e,stdout=f,stderr=subprocess.STDOUT,timeout=140)
 assert p.returncode==0,(label,p.returncode)
 log=(q/'achievements.log').read_text();assert 'PROBLEM' not in log and 'Casual' in log
 print(label,log,flush=True);return q,log

q0=a.fixture.resolve();original=(q0/'saves/save2.sav').read_bytes();sr=(q0/'control.sram.bin').read_bytes();ram=(q0/'control.wram.bin').read_bytes();so=original.find(sr);ro=original.find(ram);assert so>=0 and ro>=0
results=[]
for before in range(4):
 seed=bytearray(original);seed[so+0x1e8d+1]=before;seed[so+0x3ec5]=1;seed[ro+0x1887:ro+0x1889]=b'\1\0';seed[-4:]=(zlib.crc32(seed[:-4])&0xffffffff).to_bytes(4,'little')
 script='press left 12\npress start 12\nwait 1800\npress start 12\nwait 600\npress b 12\nwait 600\ndump opening\n'
 # Controlled scores/official goal-record fixtures, using the existing script
 # harness. The actual guest handles period ends and updates the playoff win.
 script+='poke 12d0 0100\npoke 20e8 0600\npoke 1450 01\npoke 20ea 00008300ffff\nwait 6\n'
 script+='poke 12d0 0200\npoke 20e8 0c00\npoke 1450 02\npoke 20f0 00008100ffff\nwait 6\n'
 script+='poke 12d0 0300\npoke 20e8 1200\npoke 1450 03\npoke 20f6 00008200ffff\nwait 6\ndump goals\n'
 for i in range(3):script+='poke 112a 0100\nwait 600\npress b 12\nwait 600\ndump period'+str(i)+'\n'
 script+='press start 12\nwait 1200\npress start 12\nwait 600\ndump result\nsavestate 5\nquit\n'
 q,log=run('round-'+str(before+1),seed,script)
 expected=['nhl98_first_goal','nhl98_first_win','nhl98_shutout_win','nhl98_hat_trick','nhl98_power_play_goal','nhl98_short_handed_goal','nhl98_fair_play_win',('nhl98_playoff_round_'+str(before+1) if before<3 else 'nhl98_stanley_cup')]
 actual=[line.split('from event "')[1].split('"')[0] for line in log.splitlines() if 'from event "' in line]
 data=(q/'result.sram.bin').read_bytes();progress=data[0x1e8d+1]
 print('EXPECTED',expected,'GOT',actual,'SRAM progress',before,'->',progress,flush=True)
 results.append({'round':before+1,'expected':expected,'actual':actual,'guest_series_won_after':progress,'pass':set(actual)==set(expected) and progress==before+1})
 (root/'results.json').write_text(json.dumps(results,indent=2))
 if not results[-1]['pass']:sys.exit(1)
print('PASS: all eleven events through the built game and four guest playoff clinches')
