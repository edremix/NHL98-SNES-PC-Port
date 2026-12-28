package io.edremix.nhl98;

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.security.*;
import java.util.*;
import java.util.zip.*;

/** Portable, bounded save archives. Does not export ROMs or app settings. */
public final class SaveArchive {
    static final long MAX_FILE=16L*1024*1024, MAX_TOTAL=64L*1024*1024;
    static final int MAX_FILES=256;
    static final String FORMAT="NHL98-SAVES-1", MANIFEST="backup.properties";
    public static final class Prepared implements AutoCloseable {
        final File stage; final LinkedHashMap<String,File> files;
        Prepared(File stage,LinkedHashMap<String,File> files){this.stage=stage;this.files=files;}
        public int count(){return files.size();}
        public void close() throws IOException {removeTree(stage.toPath());}
    }
    public static final class RestoreFailure extends IOException {
        public final File recoveryBackup;
        RestoreFailure(File backup,IOException cause){super(cause.getMessage(),cause);recoveryBackup=backup;}
    }
    static boolean allowed(String name){
        return name.matches("[A-Za-z0-9][A-Za-z0-9._-]{0,127}") &&
            name.toLowerCase(Locale.ROOT).matches(".*\\.(sav|srm|state|bak|png)");
    }
    static LinkedHashMap<String,File> current(File root)throws IOException {
        File folder=new File(root,"saves");LinkedHashMap<String,File> files=new LinkedHashMap<>();
        if(!folder.exists())return files;
        if(Files.isSymbolicLink(folder.toPath())||!folder.isDirectory())throw new IOException("Invalid saves directory.");
        File[] list=folder.listFiles();if(list==null)throw new IOException("Cannot read saves directory.");
        Arrays.sort(list,Comparator.comparing(File::getName));Set<String> seen=new HashSet<>();long total=0;
        for(File file:list)if(allowed(file.getName())){
            if(!file.isFile()||Files.isSymbolicLink(file.toPath()))throw new IOException("Unsupported save entry: "+file.getName());
            if(!seen.add(file.getName().toLowerCase(Locale.ROOT)))throw new IOException("Duplicate save name.");
            if(file.length()>MAX_FILE||(total+=file.length())>MAX_TOTAL||files.size()>=MAX_FILES)throw new IOException("Save data exceeds backup limits.");
            files.put(file.getName(),file);
        }
        return files;
    }
    public static int export(File root,OutputStream output)throws IOException {return export(root,output,false);}
    static int export(File root,OutputStream output,boolean allowEmpty)throws IOException {
        LinkedHashMap<String,File> files=current(root);
        if(files.isEmpty()&&!allowEmpty)throw new IOException("No saved games found. Exit the game before exporting.");
        Properties manifest=new Properties();manifest.setProperty("format",FORMAT);
        manifest.setProperty("rom.sha256",RomProvisioner.SHA256);manifest.setProperty("count",Integer.toString(files.size()));
        manifest.setProperty("created.utc",java.time.Instant.now().toString());
        try(ZipOutputStream zip=new ZipOutputStream(output)){
            int index=0;
            for(Map.Entry<String,File> entry:files.entrySet()){
                String name=entry.getKey();zip.putNextEntry(new ZipEntry("saves/"+name));MessageDigest hash=digest();long size;
                try(InputStream in=new FileInputStream(entry.getValue())){size=copy(in,zip,MAX_FILE,hash);}zip.closeEntry();
                manifest.setProperty("file."+index+".name",name);manifest.setProperty("file."+index+".size",Long.toString(size));manifest.setProperty("file."+index+".sha256",hex(hash.digest()));index++;
            }
            zip.putNextEntry(new ZipEntry(MANIFEST));manifest.store(zip,"NHL 98 saved games - no ROM included");zip.closeEntry();
        }
        return files.size();
    }
    public static Prepared prepare(InputStream input,File cache)throws IOException {
        if(!cache.isDirectory()&&!cache.mkdirs())throw new IOException("Cannot prepare backup storage.");
        File stage=Files.createTempDirectory(cache.toPath(),"nhl-save-import-").toFile();
        LinkedHashMap<String,File> files=new LinkedHashMap<>();Properties manifest=null;Set<String> seen=new HashSet<>();long total=0;
        try(ZipInputStream zip=new ZipInputStream(new BufferedInputStream(input))){
            ZipEntry entry;
            while((entry=zip.getNextEntry())!=null){
                String path=entry.getName();if(!seen.add(path.toLowerCase(Locale.ROOT)))throw new IOException("Duplicate archive entry.");
                if(entry.isDirectory()){if(!path.equals("saves/"))throw new IOException("Unsupported archive directory.");zip.closeEntry();continue;}
                if(path.equals(MANIFEST)){
                    ByteArrayOutputStream data=new ByteArrayOutputStream();copy(zip,data,65536,null);manifest=new Properties();manifest.load(new ByteArrayInputStream(data.toByteArray()));
                }else{
                    if(!path.startsWith("saves/")||!allowed(path.substring(6))||files.size()>=MAX_FILES)throw new IOException("Unsupported backup entry: "+path);
                    String name=path.substring(6);File file=new File(stage,name);
                    try(OutputStream out=new FileOutputStream(file)){total+=copy(zip,out,MAX_FILE,null);}
                    if(total>MAX_TOTAL)throw new IOException("Backup exceeds size limit.");files.put(name,file);
                }
                zip.closeEntry();
            }
            if(manifest==null||!FORMAT.equals(manifest.getProperty("format"))||!RomProvisioner.SHA256.equals(manifest.getProperty("rom.sha256")))throw new IOException("This is not a supported NHL 98 save backup.");
            int count=Integer.parseInt(manifest.getProperty("count","-1"));if(count!=files.size()||count==0)throw new IOException("Empty or incomplete backup.");
            Set<String> listed=new HashSet<>();
            for(int i=0;i<count;i++){
                String name=manifest.getProperty("file."+i+".name","");File file=files.get(name);
                if(file==null||!listed.add(name))throw new IOException("Backup manifest does not match its files.");
                long expected=Long.parseLong(manifest.getProperty("file."+i+".size","-1"));
                MessageDigest hash=digest();try(InputStream in=new FileInputStream(file)){copy(in,null,MAX_FILE,hash);}
                if(file.length()!=expected||!hex(hash.digest()).equals(manifest.getProperty("file."+i+".sha256")))throw new IOException("Backup integrity check failed: "+name);
            }
            return new Prepared(stage,files);
        }catch(Exception e){removeTree(stage.toPath());if(e instanceof IOException)throw (IOException)e;throw new IOException("Invalid save backup.",e);}
    }
    public static File restore(File root,Prepared backup)throws IOException {
        File saves=new File(root,"saves");if(!saves.isDirectory()&&!saves.mkdirs())throw new IOException("Cannot create saves directory.");
        if(Files.isSymbolicLink(saves.toPath()))throw new IOException("Invalid saves directory.");
        for(String name:backup.files.keySet()){
            File target=new File(saves,name);
            if(Files.isSymbolicLink(target.toPath())||(target.exists()&&!target.isFile()))throw new IOException("Invalid restore destination: "+name);
        }
        File backups=new File(root,"backups");if(!backups.isDirectory()&&!backups.mkdirs())throw new IOException("Cannot create rollback backup directory.");
        if(Files.isSymbolicLink(backups.toPath()))throw new IOException("Invalid backup directory.");
        File rollback=null;
        if(!current(root).isEmpty()){
            rollback=new File(backups,"before-restore-"+System.currentTimeMillis()+"-"+UUID.randomUUID()+".zip");
            try(OutputStream out=new FileOutputStream(rollback)){export(root,out,true);}
        }
        Path transaction=Files.createTempDirectory(root.toPath(),"nhl-restore-");
        List<String> committed=new ArrayList<>();Set<String> existed=new HashSet<>();
        try {
            Path originals=Files.createDirectory(transaction.resolve("previous"));Path incoming=Files.createDirectory(transaction.resolve("incoming"));
            for(Map.Entry<String,File> entry:backup.files.entrySet()){
                String name=entry.getKey();File target=new File(saves,name);
                if(target.exists()){Files.copy(target.toPath(),originals.resolve(name));existed.add(name);}
                Files.copy(entry.getValue().toPath(),incoming.resolve(name));
            }
            try {
                for(String name:backup.files.keySet()){move(incoming.resolve(name),new File(saves,name).toPath());committed.add(name);}
            }catch(IOException failure){
                Collections.reverse(committed);
                for(String name:committed)try{if(existed.contains(name))move(originals.resolve(name),new File(saves,name).toPath());else Files.deleteIfExists(new File(saves,name).toPath());}catch(IOException problem){failure.addSuppressed(problem);}
                throw failure;
            }
            return rollback;
        }catch(IOException failure){throw new RestoreFailure(rollback,failure);}
        finally{try{removeTree(transaction);}catch(IOException ignored){/* Retained only in private app storage. */}}
    }
    static void move(Path from,Path to)throws IOException {try{Files.move(from,to,StandardCopyOption.REPLACE_EXISTING,StandardCopyOption.ATOMIC_MOVE);}catch(AtomicMoveNotSupportedException e){Files.move(from,to,StandardCopyOption.REPLACE_EXISTING);}}
    static MessageDigest digest()throws IOException {try{return MessageDigest.getInstance("SHA-256");}catch(NoSuchAlgorithmException e){throw new IOException(e);}}
    static String hex(byte[] data){StringBuilder s=new StringBuilder();for(byte b:data)s.append(String.format(Locale.ROOT,"%02x",b&255));return s.toString();}
    static long copy(InputStream in,OutputStream out,long max,MessageDigest hash)throws IOException {byte[] data=new byte[32768];long size=0;int n;while((n=in.read(data))!=-1){size+=n;if(size>max)throw new IOException("Backup entry exceeds size limit.");if(out!=null)out.write(data,0,n);if(hash!=null)hash.update(data,0,n);}return size;}
    static void removeTree(Path root)throws IOException {if(!Files.exists(root,LinkOption.NOFOLLOW_LINKS))return;try(java.util.stream.Stream<Path> paths=Files.walk(root)){for(Path file:(Iterable<Path>)paths.sorted(Comparator.reverseOrder())::iterator)Files.deleteIfExists(file);}}
}
