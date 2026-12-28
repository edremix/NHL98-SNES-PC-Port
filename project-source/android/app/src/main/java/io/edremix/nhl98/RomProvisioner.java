package io.edremix.nhl98;

import java.io.*;
import java.nio.file.*;
import java.security.*;
import java.util.Locale;

/** Verifies a complete bundled image before replacing the app's ROM copy. */
public final class RomProvisioner {
    public static final long SIZE = 2097152;
    public static final String SHA256 = "8113c2cedafc8fd5a56c8638ae340fb275f263ff5c5e18d04dc6c3ebc5cfffee";
    public interface Source { InputStream open() throws IOException; }

    public static boolean isValid(File file) throws IOException {
        if (!file.isFile() || file.length() != SIZE) return false;
        try (InputStream in = new FileInputStream(file)) {
            return SHA256.equals(copyAndHash(in, null));
        }
    }

    public static void ensure(File target, Source source) throws IOException {
        if (isValid(target)) return;
        File parent = target.getAbsoluteFile().getParentFile();
        if (!parent.isDirectory() && !parent.mkdirs())
            throw new IOException("Could not create app storage.");
        File temp = File.createTempFile("nhl98-bundled-", ".tmp", parent);
        try {
            String hash;
            try (InputStream in = source.open(); OutputStream out = new FileOutputStream(temp)) {
                if (in == null) throw new IOException("The bundled ROM is unavailable.");
                hash = copyAndHash(in, out);
            }
            if (!SHA256.equals(hash)) throw new IOException("Bundled ROM verification failed.");
            try {
                Files.move(temp.toPath(), target.toPath(),
                    StandardCopyOption.REPLACE_EXISTING, StandardCopyOption.ATOMIC_MOVE);
            } catch (AtomicMoveNotSupportedException e) {
                Files.move(temp.toPath(), target.toPath(), StandardCopyOption.REPLACE_EXISTING);
            }
        } finally {
            if (temp.exists()) temp.delete();
        }
    }

    private static String copyAndHash(InputStream in, OutputStream out) throws IOException {
        try {
            MessageDigest digest = MessageDigest.getInstance("SHA-256");
            byte[] buffer = new byte[65536]; long total = 0; int count;
            while ((count = in.read(buffer)) != -1) {
                total += count;
                if (total > SIZE) throw new IOException("Bundled ROM has an unsupported size.");
                if (out != null) out.write(buffer, 0, count);
                digest.update(buffer, 0, count);
            }
            if (total != SIZE) throw new IOException("Bundled ROM is incomplete.");
            StringBuilder hex = new StringBuilder();
            for (byte value : digest.digest()) hex.append(String.format(Locale.ROOT, "%02x", value & 255));
            return hex.toString();
        } catch (NoSuchAlgorithmException e) {
            throw new IOException("SHA-256 is unavailable.", e);
        }
    }
}
