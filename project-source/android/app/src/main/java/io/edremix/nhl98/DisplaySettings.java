package io.edremix.nhl98;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

/** Changes only the selected INI keys; preserves other settings and sections. */
public final class DisplaySettings {
    public static void write(File file, boolean fill, boolean stableAudio) throws IOException {
        List<String> lines=file.exists()?Files.readAllLines(file.toPath(),StandardCharsets.UTF_8):new ArrayList<>();
        update(lines,"Graphics","IgnoreAspectRatio",fill?"1":"0");
        update(lines,"Graphics","VSync","0");
        update(lines,"Sound","AudioSamples",stableAudio?"2048":"1024");
        Path temp=Files.createTempFile(file.getAbsoluteFile().getParentFile().toPath(),"nhl-settings-",".tmp");
        try { Files.write(temp,lines,StandardCharsets.UTF_8);Files.move(temp,file.toPath(),StandardCopyOption.REPLACE_EXISTING); }
        finally { Files.deleteIfExists(temp); }
    }
    private static void update(List<String> lines,String section,String key,String value){
        int start=-1,end=lines.size();
        for(int i=0;i<lines.size();i++){String row=lines.get(i).trim();
            if(row.equalsIgnoreCase("["+section+"]")){start=i;continue;}
            if(start>=0&&row.startsWith("[")){end=i;break;}
        }
        if(start<0){lines.add("["+section+"]");lines.add(key+"="+value);return;}
        boolean set=false;
        for(int i=end-1;i>start;i--){String row=lines.get(i).trim();int at=row.indexOf('=');
            if(at>=0&&row.substring(0,at).trim().equalsIgnoreCase(key)){if(!set){lines.set(i,key+"="+value);set=true;}else lines.remove(i);}
        }
        if(!set)lines.add(start+1,key+"="+value);
    }
}
