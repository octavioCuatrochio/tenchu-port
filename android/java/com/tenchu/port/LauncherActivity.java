package com.tenchu.port;

import android.Manifest;
import android.app.Activity;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.provider.Settings;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;

/** Finds the user's disc image and starts the game with it. Looks in
 *    1. the app's own folder  /sdcard/Android/data/com.tenchu.port/files/   (no permission needed)
 *    2. /sdcard/Tenchu/       (needs storage access: "All files access" on Android 11+)
 *  for "Tenchu - Stealth Assassins (USA).bin" (or any single large .bin file there).
 *  If none is found it explains where to put it and offers to import (copy) one picked with the system
 *  file picker into the app's folder. The game data is never part of the APK. */
public class LauncherActivity extends Activity {
    static final String DISC_NAME = "Tenchu - Stealth Assassins (USA).bin";
    private static final int REQ_PICK = 1, REQ_PERM = 2;
    private static final long MIN_SIZE = 100L << 20;           // the disc image is ~600 MB

    private TextView mText;
    private Button mImport, mAccess, mRetry;
    private volatile boolean mCopying;

    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        buildUi();
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (!mCopying) check(true);
    }

    private File appDir() {
        File d = getExternalFilesDir(null);
        if (d != null) d.mkdirs();
        return d;
    }

    private static File sharedDir() { return new File(Environment.getExternalStorageDirectory(), "Tenchu"); }

    private static File findIn(File dir) {
        if (dir == null) return null;
        File exact = new File(dir, DISC_NAME);
        if (exact.isFile() && exact.canRead()) return exact;
        File[] list = dir.listFiles();
        if (list == null) return null;
        File found = null;
        for (File f : list) {
            String n = f.getName().toLowerCase();
            if (f.isFile() && f.canRead() && n.endsWith(".bin") && f.length() > MIN_SIZE) {
                if (found != null) return null;             // several candidates: only the exact name counts
                found = f;
            }
        }
        return found;
    }

    private boolean hasSharedAccess() {
        if (Build.VERSION.SDK_INT >= 30) return Environment.isExternalStorageManager();
        if (Build.VERSION.SDK_INT >= 23)
            return checkSelfPermission(Manifest.permission.READ_EXTERNAL_STORAGE) == PackageManager.PERMISSION_GRANTED;
        return true;
    }

    private void check(boolean autoStart) {
        File disc = findIn(appDir());
        if (disc == null && hasSharedAccess()) disc = findIn(sharedDir());
        if (disc != null && autoStart) { start(disc); return; }
        File app = appDir();
        StringBuilder s = new StringBuilder();
        s.append("Tenchu: Stealth Assassins (PC port)\n\n");
        s.append("This app needs your own disc image of Tenchu: Stealth Assassins (USA, PlayStation), ");
        s.append("a single-track .bin file (raw 2352-byte sectors), named\n\n    ").append(DISC_NAME).append("\n\n");
        s.append("Put it in one of these folders:\n\n");
        s.append("  • ").append(app != null ? app.getAbsolutePath() : "(app folder unavailable)");
        s.append("\n     (from a PC over USB, or with adb push; no permission needed)\n\n");
        s.append("  • ").append(sharedDir().getAbsolutePath());
        s.append(hasSharedAccess() ? "\n     (storage access granted)\n\n" : "\n     (needs storage access: button below)\n\n");
        s.append("or use \"Import disc image\" to copy it into the app folder from anywhere on the phone ");
        s.append("(takes a minute and ~600 MB of space).\n\n");
        s.append("Saves (memory card 0.MCD) and the log (tenchu.log) are kept in the app folder.");
        s.append("\n\nIn game, the PAD button at the top of the screen switches the touch controls between ");
        s.append("AUTO (hidden while a controller is connected), ON and OFF.");
        mText.setText(s);
        mAccess.setVisibility(hasSharedAccess() ? View.GONE : View.VISIBLE);
    }

    private void start(File disc) {
        Intent i = new Intent(this, TenchuActivity.class);
        i.putExtra(TenchuActivity.EXTRA_DISC, disc.getAbsolutePath());
        startActivity(i);
        finish();
    }

    private void buildUi() {
        int pad = (int) (16 * getResources().getDisplayMetrics().density);
        LinearLayout col = new LinearLayout(this);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setPadding(pad, pad, pad, pad);
        mText = new TextView(this);
        mText.setTextSize(15);
        col.addView(mText);
        mImport = new Button(this);
        mImport.setText("Import disc image…");
        mImport.setOnClickListener(v -> {
            Intent i = new Intent(Intent.ACTION_OPEN_DOCUMENT);
            i.addCategory(Intent.CATEGORY_OPENABLE);
            i.setType("*/*");
            startActivityForResult(i, REQ_PICK);
        });
        col.addView(mImport);
        mAccess = new Button(this);
        mAccess.setText("Allow access to /sdcard/Tenchu");
        mAccess.setOnClickListener(v -> requestSharedAccess());
        col.addView(mAccess);
        mRetry = new Button(this);
        mRetry.setText("Look again");
        mRetry.setOnClickListener(v -> check(true));
        col.addView(mRetry);
        col.setGravity(Gravity.START);
        ScrollView sv = new ScrollView(this);
        sv.addView(col);
        setContentView(sv);
    }

    private void requestSharedAccess() {
        if (Build.VERSION.SDK_INT >= 30) {
            try {
                startActivity(new Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION,
                                         Uri.parse("package:" + getPackageName())));
            } catch (Exception e) {
                startActivity(new Intent(Settings.ACTION_MANAGE_ALL_FILES_ACCESS_PERMISSION));
            }
        } else if (Build.VERSION.SDK_INT >= 23) {
            requestPermissions(new String[] { Manifest.permission.READ_EXTERNAL_STORAGE }, REQ_PERM);
        }
    }

    @Override
    public void onRequestPermissionsResult(int req, String[] perms, int[] res) {
        check(true);
    }

    @Override
    protected void onActivityResult(int req, int res, Intent data) {
        super.onActivityResult(req, res, data);
        if (req != REQ_PICK || res != RESULT_OK || data == null || data.getData() == null) return;
        final Uri uri = data.getData();
        final File dir = appDir();
        if (dir == null) { mText.setText("The app folder is not available (no external storage?)."); return; }
        mCopying = true;
        mImport.setEnabled(false); mRetry.setEnabled(false); mAccess.setEnabled(false);
        mText.setText("Importing…");
        new Thread(() -> {
            File part = new File(dir, DISC_NAME + ".part"), dst = new File(dir, DISC_NAME);
            String err = null;
            long total = 0;
            try (InputStream in = getContentResolver().openInputStream(uri);
                 OutputStream out = new FileOutputStream(part)) {
                byte[] buf = new byte[1 << 20];
                int n;
                long shown = 0;
                while ((n = in.read(buf)) > 0) {
                    out.write(buf, 0, n);
                    total += n;
                    if (total - shown >= (16L << 20)) {
                        shown = total;
                        final long mb = total >> 20;
                        runOnUiThread(() -> mText.setText("Importing… " + mb + " MB"));
                    }
                }
            } catch (Exception e) {
                err = e.toString();
            }
            if (err == null && total < MIN_SIZE) err = "the file is too small to be the disc image (" + total + " bytes)";
            if (err == null && !part.renameTo(dst)) err = "cannot rename " + part;
            if (err != null) part.delete();
            final String fe = err;
            runOnUiThread(() -> {
                mCopying = false;
                mImport.setEnabled(true); mRetry.setEnabled(true); mAccess.setEnabled(true);
                if (fe != null) { check(false); mText.setText("Import failed: " + fe + "\n\n" + mText.getText()); }
                else check(true);
            });
        }).start();
    }
}
