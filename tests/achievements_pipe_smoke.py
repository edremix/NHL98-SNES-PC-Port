"""Windows SDK channel smoke check against the actual game executable.

Supply a private mid-match snapshot with an unchanged 0:0 score and P1 on
the away team. The scripted fixture changes that score once, and must be
reported as Casual. Never use a real RecompLauncher session for this test.
"""
import argparse,ctypes,json,os,shutil,subprocess,threading,uuid
from ctypes import wintypes as W
from pathlib import Path

def main():
 p=argparse.ArgumentParser(description=__doc__)
 for name in ['exe','rom','snapshot','list','work']:p.add_argument('--'+name,type=Path,required=True)
 a=p.parse_args();qa=a.work.resolve();qa.mkdir(parents=True,exist_ok=False)
 k=ctypes.WinDLL('kernel32',use_last_error=True)
 k.CreateNamedPipeW.argtypes=[W.LPCWSTR,W.DWORD,W.DWORD,W.DWORD,W.DWORD,W.DWORD,W.DWORD,W.LPVOID];k.CreateNamedPipeW.restype=W.HANDLE
 k.ConnectNamedPipe.argtypes=[W.HANDLE,W.LPVOID];k.ReadFile.argtypes=[W.HANDLE,W.LPVOID,W.DWORD,ctypes.POINTER(W.DWORD),W.LPVOID]
 k.WriteFile.argtypes=k.ReadFile.argtypes;k.CloseHandle.argtypes=[W.HANDLE];k.DisconnectNamedPipe.argtypes=[W.HANDLE]
 name='\\\\.\\pipe\\NHL98-ach-test-'+uuid.uuid4().hex;pipe=k.CreateNamedPipeW(name,3,0,1,65536,65536,0,None)
 assert pipe not in (None,ctypes.c_void_p(-1).value)
 messages=[];errors=[];listing=json.loads(a.list.read_text(encoding='utf8'))
 def server():
  try:
   connected=k.ConnectNamedPipe(pipe,None)
   assert connected or ctypes.get_last_error()==535
   pending=b'';buffer=ctypes.create_string_buffer(65536);got=W.DWORD()
   while k.ReadFile(pipe,buffer,len(buffer),ctypes.byref(got),None) and got.value:
    pending+=buffer.raw[:got.value]
    while b'\n' in pending:
     raw,pending=pending.split(b'\n',1);m=json.loads(raw);messages.append(m)
     if m['t']=='hello':
      reply=(json.dumps({'t':'list','achievements':listing['achievements']})+'\n'+json.dumps({'t':'quiet'})+'\n'+json.dumps({'t':'peek','address':0x12ce,'size':4,'seq':73})+'\n').encode()
      sent=W.DWORD();assert k.WriteFile(pipe,reply,len(reply),ctypes.byref(sent),None) and sent.value==len(reply)
  except Exception as e:errors.append(str(e))
  finally:k.DisconnectNamedPipe(pipe);k.CloseHandle(pipe)
 t=threading.Thread(target=server,daemon=True);t.start()
 exe=qa/'NHL98Recomp.exe';shutil.copy2(a.exe,exe);snapshot=qa/'resume.sav';shutil.copy2(a.snapshot,snapshot)
 data=qa/'recompdata';data.mkdir();cfg=data/'config.ini';cfg.write_text('[Graphics]\nOutputMethod=SDL-Software\nNewRenderer=0\n[General]\nDisableFrameDelay=1\nAutosave=0\n')
 script=qa/'fixture.txt';script.write_text('wait 20\npoke 12d0 0100\nwait 60\nquit\n')
 env=os.environ.copy();env.pop('RL_ACH_TEST',None);env.update(RL_SESSION=name,RECOMPLAUNCHER='1',RECOMPLAUNCHER_DATA=str(data),SDL_VIDEODRIVER='dummy',SDL_AUDIODRIVER='dummy')
 with (qa/'run.log').open('w') as f:process=subprocess.run([str(exe),'--no-launcher','--rom',str(a.rom.resolve()),'--config',str(cfg),'--resume-state',str(snapshot),'--script',str(script)],env=env,cwd=qa,stdout=f,stderr=subprocess.STDOUT,timeout=35)
 t.join(3);assert process.returncode==0 and not errors and not t.is_alive(),(process.returncode,errors)
 (qa/'messages.json').write_text(json.dumps(messages,indent=2))
 assert messages[0]['t']=='hello' and messages[0]['console']=='snes' and messages[0]['version']=='1.2.1'
 assert any(m['t']=='save_loaded' for m in messages)
 assert any(m['t']=='casual' and m['reason']=='save_state' for m in messages)
 assert any(m['t']=='casual' and m['reason']=='input_script' for m in messages)
 assert [m['name'] for m in messages if m['t']=='event']==['nhl98_first_goal']
 assert any(m['t']=='mem' and m['seq']==73 and len(m['hex'])==8 for m in messages)
 print('PASS: SDK hello/list/quiet/peek, goal event, save-load and script Casual markers; no loaded-match win')

if __name__=='__main__':main()
