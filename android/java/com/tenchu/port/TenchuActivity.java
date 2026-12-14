package com.tenchu.port;

import android.content.pm.ActivityInfo;
import android.os.Bundle;
import android.view.ViewGroup;
import android.view.WindowManager;

import org.libsdl.app.SDLActivity;

/** The game: SDL's activity running libmain.so (SDL_main -> the port's main) with the disc image as argv[1].
 *  Started by LauncherActivity, which finds the disc image and passes its path as the "disc" extra. */
public class TenchuActivity extends SDLActivity {
    public static final String EXTRA_DISC = "disc";

    private TouchControls mTouch;

    @Override
    protected String[] getLibraries() {
        // dependencies first: the bundled libc++ and OpenAL, then SDL2 and the game (last = main shared object)
        return new String[] { "c++_shared", "openal", "SDL2", "main" };
    }

    @Override
    protected String[] getArguments() {
        String disc = getIntent() != null ? getIntent().getStringExtra(EXTRA_DISC) : null;
        return disc != null ? new String[] { disc } : new String[0];
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE);
        super.onCreate(savedInstanceState);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (mLayout != null) {
            mTouch = new TouchControls(this);
            mLayout.addView(mTouch, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                                                               ViewGroup.LayoutParams.MATCH_PARENT));
        }
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (mTouch != null) mTouch.updateVisibility();
    }

    @Override
    protected void onPause() {
        if (mTouch != null) mTouch.releaseAll();
        super.onPause();
    }

    /** Always landscape, whatever SDL derives from the window size. */
    @Override
    public void setOrientationBis(int w, int h, boolean resizable, String hint) {
        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE);
    }
}
