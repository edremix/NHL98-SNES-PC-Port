package io.edremix.nhl98;

import android.app.*;
import android.os.Bundle;
import android.content.*;
import android.net.Uri;
import android.view.*;
import android.widget.*;
import java.io.*;
import java.security.MessageDigest;

public class LauncherActivity extends Activity {
    static final String HASH="8113c2cedafc8fd5a56c8638ae340fb275f263ff5c5e18d04dc6c3ebc5cfffee";
    static final int PICK_ROM=98, EXPORT_SAVES=101, IMPORT_SAVES=102;
    Button exportSaves,importSaves; File pendingExportFile;
    TextView status; Button play, choose; boolean busy; boolean bundledReady;
    File root() { File dir=getExternalFilesDir(null); return dir!=null?dir:getFilesDir(); }
    File rom() { return new File(root(),"NHL98-USA.sfc"); }
    public void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout box=new LinearLayout(this); box.setOrientation(1);
        int pad=(int)(24*getResources().getDisplayMetrics().density);box.setPadding(pad,pad,pad,pad);
        ScrollView scroll=new ScrollView(this);scroll.addView(box);setContentView(scroll);
        TextView title=new TextView(this);title.setText("NHL 98 SNES PC-Port by edremix");title.setTextSize(26);box.addView(title);
        TextView subtitle=new TextView(this);subtitle.setText(BuildConfig.BUNDLED_ROM ? "Android ARM64 - 1.3.0\nOriginal graphics / 4:3\n\nThe original NHL 98 (USA) ROM is included. The app verifies and prepares it automatically." : "Android ARM64 - 1.3.0\nOriginal graphics / 4:3\n\nSelect your original NHL 98 (USA) ROM to import a verified copy.");box.addView(subtitle);
        status=new TextView(this);status.setPadding(0,pad,0,pad);box.addView(status);
        choose=new Button(this);choose.setText("Select NHL 98 ROM");choose.setOnClickListener(v->{Intent i=new Intent(Intent.ACTION_OPEN_DOCUMENT);i.addCategory(Intent.CATEGORY_OPENABLE);i.setType("*/*");startActivityForResult(i,PICK_ROM);});box.addView(choose);
        TextView displayLabel=new TextView(this);displayLabel.setText("Display format");box.addView(displayLabel);
        Spinner display=new Spinner(this);display.setAdapter(new ArrayAdapter<String>(this,android.R.layout.simple_spinner_dropdown_item,new String[]{"Original 4:3 (side bars)","Fill screen (stretched)"}));display.setSelection(getPreferences(0).getBoolean("fill_screen",false)?1:0);box.addView(display);
        display.setOnItemSelectedListener(new android.widget.AdapterView.OnItemSelectedListener(){public void onNothingSelected(android.widget.AdapterView<?> parent){} public void onItemSelected(android.widget.AdapterView<?> parent,View view,int position,long id){getPreferences(0).edit().putBoolean("fill_screen",position==1).apply();}});
        TextView audioLabel=new TextView(this);audioLabel.setText("Audio buffering");box.addView(audioLabel);
        Spinner audio=new Spinner(this);audio.setAdapter(new ArrayAdapter<String>(this,android.R.layout.simple_spinner_dropdown_item,new String[]{"Stable (larger buffer)","Balanced (lower latency)"}));audio.setSelection(getPreferences(0).getBoolean("stable_audio",true)?0:1);box.addView(audio);
        audio.setOnItemSelectedListener(new android.widget.AdapterView.OnItemSelectedListener(){public void onNothingSelected(android.widget.AdapterView<?> parent){} public void onItemSelected(android.widget.AdapterView<?> parent,View view,int position,long id){getPreferences(0).edit().putBoolean("stable_audio",position==0).apply();}});
        play=new Button(this);play.setText("Play NHL 98");play.setOnClickListener(v->{try{DisplaySettings.write(new File(root(),"config.local.ini"),getPreferences(0).getBoolean("fill_screen",false),getPreferences(0).getBoolean("stable_audio",true));Intent game=new Intent(this,GameActivity.class);String session=getIntent().getStringExtra("RL_SESSION");if(session!=null)game.putExtra("RL_SESSION",session);startActivity(game);}catch(IOException e){status.setText("Could not save display/audio settings: "+e.getMessage());}});box.addView(play);
        Button help=new Button(this);help.setText("Installation and controls");help.setOnClickListener(v->{try(InputStream in=getAssets().open(BuildConfig.BUNDLED_ROM ? "BUNDLED-GUIDE.txt" : "GUIDE.txt")){ByteArrayOutputStream b=new ByteArrayOutputStream();byte[] buf=new byte[4096];int n;while((n=in.read(buf))>0)b.write(buf,0,n);TextView text=new TextView(this);text.setPadding(24,16,24,16);text.setText(b.toString("UTF-8"));ScrollView s=new ScrollView(this);s.addView(text);new AlertDialog.Builder(this).setTitle("NHL 98 by edremix").setView(s).setPositiveButton("Close",null).show();}catch(Exception e){status.setText("Could not open guide.");}});box.addView(help);
        TextView savesLabel=new TextView(this);savesLabel.setText("Saved games and backups");box.addView(savesLabel);
        exportSaves=new Button(this);exportSaves.setText("Export saved games");exportSaves.setOnClickListener(v->chooseSaveExport());box.addView(exportSaves);
        importSaves=new Button(this);importSaves.setText("Import saved games");importSaves.setOnClickListener(v->{if(busy)return;Intent i=new Intent(Intent.ACTION_OPEN_DOCUMENT);i.addCategory(Intent.CATEGORY_OPENABLE);i.setType("*/*");startActivityForResult(i,IMPORT_SAVES);});box.addView(importSaves);
        Button diagnostics=new Button(this);diagnostics.setText("Audio diagnostics");diagnostics.setOnClickListener(v->{
          try{File log=new File(root(),"audio-diagnostics.csv");String body="Device: "+android.os.Build.MANUFACTURER+" "+android.os.Build.MODEL+" / Android "+android.os.Build.VERSION.RELEASE+"\n";
            body+=log.exists()?new String(java.nio.file.Files.readAllBytes(log.toPath()),java.nio.charset.StandardCharsets.UTF_8):"No game session recorded yet.";
            final String report=body;TextView text=new TextView(this);text.setText(report);text.setTextIsSelectable(true);text.setPadding(20,10,20,10);ScrollView view=new ScrollView(this);view.addView(text);
            new AlertDialog.Builder(this).setTitle("Local audio diagnostics").setView(view).setPositiveButton("Copy",(d,which)->{android.content.ClipboardManager clip=(android.content.ClipboardManager)getSystemService(CLIPBOARD_SERVICE);clip.setPrimaryClip(android.content.ClipData.newPlainText("NHL 98 audio diagnostics",report));}).setNegativeButton("Close",null).show();
          }catch(Exception e){status.setText("Could not read diagnostics: "+e.getMessage());}
        });box.addView(diagnostics);
        if(BuildConfig.BUNDLED_ROM){choose.setVisibility(View.GONE);prepareBundledRom();}else{refresh();}
    }
    void refresh(){if(busy)return;boolean ready=BuildConfig.BUNDLED_ROM?bundledReady:rom().isFile()&&rom().length()==2097152;play.setEnabled(ready);status.setText(ready?"ROM imported. Ready to play.":"No supported ROM imported yet.");}
    void prepareBundledRom(){
      busy=true; bundledReady=false; play.setEnabled(false); status.setText("Preparing and verifying included ROM...");
      new Thread(()->{
        String failure=null;
        try{RomProvisioner.ensure(rom(),()->getAssets().open("roms/NHL98-USA.sfc"));}
        catch(Exception e){failure=e.getMessage();}
        final String error=failure;
        runOnUiThread(()->{
          busy=false;bundledReady=error==null;refresh();
          if(error!=null){status.setText(error);new AlertDialog.Builder(this).setTitle("ROM preparation failed").setMessage(error).setPositiveButton("Retry",(dialog,which)->prepareBundledRom()).setNegativeButton("Close",null).show();}
        });
      },"nhl98-bundled-rom").start();
    }
    void saveBusy(boolean value,String message){busy=value;choose.setEnabled(!value);exportSaves.setEnabled(!value);importSaves.setEnabled(!value);if(value)play.setEnabled(false);else refresh();if(message!=null)status.setText(message);}
    void requestSaveExport(File previous){
      pendingExportFile=previous;Intent i=new Intent(Intent.ACTION_CREATE_DOCUMENT);i.addCategory(Intent.CATEGORY_OPENABLE);i.setType("application/zip");
      String stamp=new java.text.SimpleDateFormat("yyyyMMdd-HHmmss",java.util.Locale.ROOT).format(new java.util.Date());
      i.putExtra(Intent.EXTRA_TITLE,"NHL98-"+(previous==null?"saves-":"previous-saves-")+stamp+".zip");startActivityForResult(i,EXPORT_SAVES);
    }
    void chooseSaveExport(){if(busy)return;
      try{
        String path=getPreferences(0).getString("last_save_rollback","");File old=path.isEmpty()?null:new File(path);
        if(old!=null&&old.isFile()&&old.getCanonicalFile().getParentFile().equals(new File(root(),"backups").getCanonicalFile())){
          final File previous=old;new AlertDialog.Builder(this).setTitle("Export saved games").setItems(new String[]{"Current saved games","Previous saves before last restore"},(d,which)->{
            try{if(which==0&&SaveArchive.current(root()).isEmpty()){status.setText("No saved games found. Exit the game before exporting.");return;}requestSaveExport(which==0?null:previous);}catch(Exception e){status.setText(e.getMessage());}
          }).show();
        }else{if(SaveArchive.current(root()).isEmpty()){status.setText("No saved games found. Exit the game before exporting.");return;}requestSaveExport(null);}
      }catch(Exception e){status.setText("Could not prepare export: "+e.getMessage());}
    }
    void exportSaveDocument(Uri uri){
      final File previous=pendingExportFile;pendingExportFile=null;saveBusy(true,"Exporting saved games...");
      new Thread(()->{String message;
        try(OutputStream out=getContentResolver().openOutputStream(uri,"w")){
          if(out==null)throw new IOException("Cannot open the selected document.");
          if(previous==null){int count=SaveArchive.export(root(),out);message="Exported "+count+" save files. This ZIP can survive app uninstall; keep it outside app storage.";}
          else{try(InputStream in=new FileInputStream(previous)){SaveArchive.copy(in,out,SaveArchive.MAX_TOTAL,null);}message="Previous saves exported. Keep this ZIP outside app storage.";}
        }catch(Exception e){message="Save export failed: "+e.getMessage();}
        final String done=message;runOnUiThread(()->saveBusy(false,done));
      },"nhl98-save-export").start();
    }
    void importSaveDocument(Uri uri){
      saveBusy(true,"Checking backup contents and integrity...");
      new Thread(()->{try(InputStream in=getContentResolver().openInputStream(uri)){
        if(in==null)throw new IOException("Cannot read the selected backup.");
        SaveArchive.Prepared prepared=SaveArchive.prepare(in,getCacheDir());
        runOnUiThread(()->{saveBusy(false,null);new AlertDialog.Builder(this).setTitle("Restore NHL 98 saved games?")
          .setMessage("Restore "+prepared.count()+" verified save files? Files with matching names will be replaced. Your current saves will first be kept as a rollback ZIP; other saves remain untouched. Use Export saved games to save the rollback outside the app if needed.")
          .setPositiveButton("Restore",(d,which)->restoreSaveBackup(prepared))
          .setNegativeButton("Cancel",(d,which)->{try{prepared.close();}catch(IOException ignored){}}).setOnCancelListener(d->{try{prepared.close();}catch(IOException ignored){}}).show();});
      }catch(Exception e){runOnUiThread(()->saveBusy(false,"Backup rejected; saves were not changed: "+e.getMessage()));}
      },"nhl98-save-check").start();
    }
    void restoreSaveBackup(SaveArchive.Prepared prepared){saveBusy(true,"Backing up current saves and restoring...");
      new Thread(()->{String message;
        try{File previous=SaveArchive.restore(root(),prepared);if(previous!=null){getPreferences(0).edit().putString("last_save_rollback",previous.getAbsolutePath()).apply();message="Saved games restored. Previous saves are retained; Export saved games offers the last rollback backup.";}else{getPreferences(0).edit().remove("last_save_rollback").apply();message="Saved games restored. There were no previous saves to back up.";}}
        catch(Exception e){if(e instanceof SaveArchive.RestoreFailure&&((SaveArchive.RestoreFailure)e).recoveryBackup!=null){getPreferences(0).edit().putString("last_save_rollback",((SaveArchive.RestoreFailure)e).recoveryBackup.getAbsolutePath()).apply();}message="Restore failed: "+e.getMessage()+". Export saved games offers the previous-save backup when available.";}
        finally{try{prepared.close();}catch(IOException ignored){}}
        final String done=message;runOnUiThread(()->saveBusy(false,done));
      },"nhl98-save-restore").start();
    }
    protected void onResume(){super.onResume();if(status!=null)refresh();}
    protected void onActivityResult(int request,int result,Intent data){super.onActivityResult(request,result,data);
      if(request==EXPORT_SAVES||request==IMPORT_SAVES){if(result==RESULT_OK&&data!=null&&data.getData()!=null){if(request==EXPORT_SAVES)exportSaveDocument(data.getData());else importSaveDocument(data.getData());}else pendingExportFile=null;return;}
      if(request!=PICK_ROM||result!=RESULT_OK||data==null||data.getData()==null)return;Uri uri=data.getData();busy=true;choose.setEnabled(false);play.setEnabled(false);status.setText("Copying and verifying ROM...");
      new Thread(()->{File part=new File(root(),"rom-import.tmp");String error=null;
       try(InputStream in=getContentResolver().openInputStream(uri);OutputStream output=new FileOutputStream(part)){
        if(in==null)throw new IOException("Could not read the selected file.");MessageDigest md=MessageDigest.getInstance("SHA-256");byte[] buffer=new byte[65536];long total=0;int n;
        while((n=in.read(buffer))!=-1){total+=n;if(total>2097152)throw new IOException("Unsupported ROM size. Select the original 2,097,152-byte USA image.");output.write(buffer,0,n);md.update(buffer,0,n);}output.close();
        StringBuilder hex=new StringBuilder();for(byte b:md.digest())hex.append(String.format(java.util.Locale.ROOT,"%02x",b&255));
        if(total!=2097152||!HASH.equals(hex.toString()))throw new IOException("Unsupported ROM. Select the original, unmodified NHL 98 (USA) image. Patched, headered and other-region files are not accepted.");
        if(!part.renameTo(rom()))throw new IOException("Could not save the verified ROM.");
       }catch(Exception e){error=e.getMessage();part.delete();}
       final String message=error;runOnUiThread(()->{busy=false;choose.setEnabled(true);refresh();if(message!=null){status.setText(message);new AlertDialog.Builder(this).setTitle("ROM import failed").setMessage(message).setPositiveButton("OK",null).show();}});
      }, "nhl98-rom-import").start();
    }
}
