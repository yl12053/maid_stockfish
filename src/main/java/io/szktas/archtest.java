package io.szktas;

import java.io.IOException;
import java.io.InputStream;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;

public class archtest {
    static {
        String osname = System.getProperty("os.name").toLowerCase();
        String path = null;

        if (osname.startsWith("windows")) {
            path = "META-INF/archtest/archtest.dll";
        }

        assert path != null;

        String[] parts = path.split("/");
        String filename = parts[parts.length - 1];

        try {
            Path tempFile = Files.createTempFile("io_szktas_jni_", "_" + filename);
            tempFile.toFile().deleteOnExit();

            InputStream is = archtest.class.getClassLoader().getResourceAsStream(path);
            assert is != null;

            Files.copy(is, tempFile, StandardCopyOption.REPLACE_EXISTING);
            System.load(tempFile.toAbsolutePath().toString());
            is.close();
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    public static native int getAvailableVector();
}
