package com.tenchu.port;

import android.content.Context;
import android.content.SharedPreferences;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.hardware.input.InputManager;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.widget.Toast;

import org.libsdl.app.SDLActivity;

/** On-screen PlayStation pad drawn over the game. Each button sends the keyboard key that PsyCross maps to
 *  that pad button (PsyX_main.cpp defaults: X square, V circle, Z triangle, C cross, Shift L1/R1, Ctrl L2/R2,
 *  arrows d-pad, Space select, Enter start) through SDL's own key path, so the game sees a normal pad.
 *  A small "PAD" toggle at the top centre cycles the mode, saved across runs:
 *    AUTO  shown unless a game controller is connected (default)
 *    ON    always shown
 *    OFF   never shown (only the toggle stays, faintly) */
public class TouchControls extends View implements InputManager.InputDeviceListener {
    private static final class Button {
        final String label; final int key; final boolean round;
        float cx, cy, r;            // centre and radius (px), set in layout()
        Button(String label, int key, boolean round) { this.label = label; this.key = key; this.round = round; }
    }

    private final Button[] mButtons = {
        new Button("△", KeyEvent.KEYCODE_Z, true),            // triangle
        new Button("○", KeyEvent.KEYCODE_V, true),            // circle
        new Button("✕", KeyEvent.KEYCODE_C, true),            // cross
        new Button("□", KeyEvent.KEYCODE_X, true),            // square
        new Button("L1", KeyEvent.KEYCODE_SHIFT_LEFT, false),
        new Button("L2", KeyEvent.KEYCODE_CTRL_LEFT, false),
        new Button("R1", KeyEvent.KEYCODE_SHIFT_RIGHT, false),
        new Button("R2", KeyEvent.KEYCODE_CTRL_RIGHT, false),
        new Button("SELECT", KeyEvent.KEYCODE_SPACE, false),
        new Button("START", KeyEvent.KEYCODE_ENTER, false),
    };
    private static final int[] DPAD = { KeyEvent.KEYCODE_DPAD_RIGHT, KeyEvent.KEYCODE_DPAD_DOWN,
                                        KeyEvent.KEYCODE_DPAD_LEFT, KeyEvent.KEYCODE_DPAD_UP };
    static final int MODE_AUTO = 0, MODE_ON = 1, MODE_OFF = 2;
    private static final String[] MODE_NAME = { "AUTO", "ON", "OFF" };
    private static final String PREFS = "settings", KEY_MODE = "touch_mode";
    private int mMode;
    private boolean mShowPad = true;
    private float mTogX, mTogY, mTogHw, mTogHh;     // the mode toggle (pill), set in onSizeChanged()
    private int mTogPointer = -1;                   // pointer id currently pressing the toggle
    private float mPadX, mPadY, mPadR;
    // right analog stick (camera, modern controls): the pointer that went down on it drags the knob
    private float mStickX, mStickY, mStickR;
    private int mStickPointer = -1;
    private float mKnobX, mKnobY;                   // -1..1
    private boolean mLeftHeld;                      // the d-pad's exact direction sent as the left stick

    /** libmain.so (src/port/android_app.c): which 0 = left, 1 = right; x, y -1..1, y down */
    private static native void nativeStick(int which, boolean held, float x, float y);
    private static void stick(int which, boolean held, float x, float y) {
        try { nativeStick(which, held, x, y); } catch (UnsatisfiedLinkError e) { /* library not loaded yet */ }
    }
    private final java.util.HashSet<Integer> mDown = new java.util.HashSet<>();
    private final Paint mFill = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint mLine = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint mText = new Paint(Paint.ANTI_ALIAS_FLAG);

    public TouchControls(Context c) {
        super(c);
        mLine.setStyle(Paint.Style.STROKE);
        mText.setTextAlign(Paint.Align.CENTER);
        mText.setColor(Color.argb(170, 255, 255, 255));
        mMode = prefs().getInt(KEY_MODE, MODE_AUTO);
        if (mMode < MODE_AUTO || mMode > MODE_OFF) mMode = MODE_AUTO;
        InputManager im = (InputManager) c.getSystemService(Context.INPUT_SERVICE);
        if (im != null) im.registerInputDeviceListener(this, null);
    }

    static boolean gamepadConnected() {
        for (int id : InputDevice.getDeviceIds()) {
            InputDevice d = InputDevice.getDevice(id);
            if (d == null || d.isVirtual()) continue;
            int s = d.getSources();
            if ((s & InputDevice.SOURCE_GAMEPAD) == InputDevice.SOURCE_GAMEPAD
                    || (s & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK) return true;
        }
        return false;
    }

    private SharedPreferences prefs() { return getContext().getSharedPreferences(PREFS, Context.MODE_PRIVATE); }

    void updateVisibility() {
        boolean show = mMode == MODE_ON || (mMode == MODE_AUTO && !gamepadConnected());
        if (!show) releaseAll();
        mShowPad = show;
        // In AUTO with a controller attached the whole overlay goes away (nothing on screen, no touches eaten).
        setVisibility(show || mMode == MODE_OFF ? VISIBLE : GONE);
        invalidate();
    }

    private void cycleMode() {
        mMode = (mMode + 1) % 3;
        prefs().edit().putInt(KEY_MODE, mMode).apply();
        updateVisibility();
        String what = mMode == MODE_AUTO ? "auto (hidden while a controller is connected)"
                    : mMode == MODE_ON ? "always on" : "off";
        Toast.makeText(getContext(), "Touch controls: " + what, Toast.LENGTH_SHORT).show();
    }

    private boolean onToggle(float x, float y) {
        return Math.abs(x - mTogX) <= mTogHw * 1.3f && Math.abs(y - mTogY) <= mTogHh * 1.6f;
    }

    @Override public void onInputDeviceAdded(int id) { updateVisibility(); }
    @Override public void onInputDeviceRemoved(int id) { updateVisibility(); }
    @Override public void onInputDeviceChanged(int id) { updateVisibility(); }

    @Override
    protected void onSizeChanged(int w, int h, int ow, int oh) {
        float u = Math.min(w, h) / 9f;                 // layout unit
        mPadR = 1.55f * u; mPadX = 0.4f * u + mPadR; mPadY = h - 0.4f * u - mPadR;
        float fx = w - 0.4f * u - 1.6f * u, fy = h - 0.4f * u - 1.6f * u, d = 1.0f * u, r = 0.55f * u;
        place(0, fx, fy - d, r); place(1, fx + d, fy, r); place(2, fx, fy + d, r); place(3, fx - d, fy, r);
        float sr = 0.5f * u;
        place(4, 0.4f * u + 1.3f * sr, 0.3f * u + 3.4f * sr, sr); place(5, 0.4f * u + 1.3f * sr, 0.3f * u + sr, sr);
        place(6, w - 0.4f * u - 1.3f * sr, 0.3f * u + 3.4f * sr, sr); place(7, w - 0.4f * u - 1.3f * sr, 0.3f * u + sr, sr);
        place(8, w / 2f - 1.6f * u, h - 0.7f * u, 0.45f * u); place(9, w / 2f + 1.6f * u, h - 0.7f * u, 0.45f * u);
        mStickR = 1.15f * u; mStickX = fx - 1.0f * u - 0.55f * u - 0.5f * u - mStickR; mStickY = h - 0.4f * u - mStickR - 0.2f * u;
        mTogX = w / 2f; mTogHh = 0.3f * u; mTogY = 0.2f * u + mTogHh; mTogHw = 1.0f * u;
        mLine.setStrokeWidth(Math.max(2f, u * 0.05f));
        mText.setTextSize(0.4f * u);
    }

    private void place(int i, float x, float y, float r) { mButtons[i].cx = x; mButtons[i].cy = y; mButtons[i].r = r; }

    @Override
    protected void onDraw(Canvas c) {
        // the mode toggle: always drawn, faint when the pad is off
        int on = mShowPad ? 1 : 0;
        mFill.setColor(Color.argb(mTogPointer >= 0 ? 110 : (on == 1 ? 40 : 25), 255, 255, 255));
        mLine.setColor(Color.argb(on == 1 ? 110 : 60, 255, 255, 255));
        c.drawRoundRect(mTogX - mTogHw, mTogY - mTogHh, mTogX + mTogHw, mTogY + mTogHh, mTogHh, mTogHh, mFill);
        c.drawRoundRect(mTogX - mTogHw, mTogY - mTogHh, mTogX + mTogHw, mTogY + mTogHh, mTogHh, mTogHh, mLine);
        float ts = mText.getTextSize();
        mText.setTextSize(ts * 0.7f);
        c.drawText("PAD: " + MODE_NAME[mMode], mTogX, mTogY + mText.getTextSize() * 0.35f, mText);
        mText.setTextSize(ts);
        if (!mShowPad) return;
        mFill.setColor(Color.argb(40, 255, 255, 255));
        mLine.setColor(Color.argb(110, 255, 255, 255));
        c.drawCircle(mPadX, mPadY, mPadR, mFill);
        c.drawCircle(mPadX, mPadY, mPadR, mLine);
        String[] arrows = { "▶", "▼", "◀", "▲" };
        for (int k = 0; k < 4; k++) {
            double a = k * Math.PI / 2;
            float x = mPadX + (float) Math.cos(a) * mPadR * 0.62f, y = mPadY + (float) Math.sin(a) * mPadR * 0.62f;
            if (mDown.contains(DPAD[k])) { mFill.setColor(Color.argb(90, 255, 255, 255)); c.drawCircle(x, y, mPadR * 0.3f, mFill); }
            c.drawText(arrows[k], x, y + mText.getTextSize() * 0.35f, mText);
        }
        // right stick: base and knob
        mFill.setColor(Color.argb(mStickPointer >= 0 ? 60 : 30, 255, 255, 255));
        c.drawCircle(mStickX, mStickY, mStickR, mFill);
        c.drawCircle(mStickX, mStickY, mStickR, mLine);
        float kx = mStickX + mKnobX * mStickR * 0.6f, ky = mStickY + mKnobY * mStickR * 0.6f;
        mFill.setColor(Color.argb(mStickPointer >= 0 ? 120 : 60, 255, 255, 255));
        c.drawCircle(kx, ky, mStickR * 0.42f, mFill);
        c.drawCircle(kx, ky, mStickR * 0.42f, mLine);
        float ts2 = mText.getTextSize();
        mText.setTextSize(ts2 * 0.6f);
        c.drawText("CAM", kx, ky + mText.getTextSize() * 0.35f, mText);
        mText.setTextSize(ts2);
        for (Button b : mButtons) {
            mFill.setColor(mDown.contains(b.key) ? Color.argb(110, 255, 255, 255) : Color.argb(40, 255, 255, 255));
            if (b.round) {
                c.drawCircle(b.cx, b.cy, b.r, mFill);
                c.drawCircle(b.cx, b.cy, b.r, mLine);
            } else {
                float hw = b.r * 1.5f, hh = b.r * 0.75f;
                c.drawRoundRect(b.cx - hw, b.cy - hh, b.cx + hw, b.cy + hh, hh, hh, mFill);
                c.drawRoundRect(b.cx - hw, b.cy - hh, b.cx + hw, b.cy + hh, hh, hh, mLine);
            }
            c.drawText(b.label, b.cx, b.cy + mText.getTextSize() * 0.35f, mText);
        }
    }

    @Override
    public boolean onTouchEvent(MotionEvent e) {
        int action = e.getActionMasked();
        int ai = e.getActionIndex();
        // the toggle: a pointer that goes down on it belongs to it until it lifts; the mode changes on release
        if ((action == MotionEvent.ACTION_DOWN || action == MotionEvent.ACTION_POINTER_DOWN)
                && mTogPointer < 0 && onToggle(e.getX(ai), e.getY(ai))) {
            mTogPointer = e.getPointerId(ai);
            invalidate();
        }
        boolean togUp = false;
        if (mTogPointer >= 0 && (action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_CANCEL
                || (action == MotionEvent.ACTION_POINTER_UP && e.getPointerId(ai) == mTogPointer))) {
            togUp = action != MotionEvent.ACTION_CANCEL && onToggle(e.getX(ai), e.getY(ai));
            mTogPointer = -1;
            invalidate();
        }
        if (mShowPad) {
            // the right stick: owned by the pointer that went down on it
            if ((action == MotionEvent.ACTION_DOWN || action == MotionEvent.ACTION_POINTER_DOWN) && mStickPointer < 0
                    && Math.hypot(e.getX(ai) - mStickX, e.getY(ai) - mStickY) <= mStickR * 1.15f) {
                mStickPointer = e.getPointerId(ai);
            }
            if (mStickPointer >= 0 && (action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_CANCEL
                    || (action == MotionEvent.ACTION_POINTER_UP && e.getPointerId(ai) == mStickPointer))) {
                mStickPointer = -1;
                mKnobX = mKnobY = 0f;
                stick(1, false, 0f, 0f);
                invalidate();
            }
            java.util.HashSet<Integer> now = new java.util.HashSet<>();
            float lx = 0f, ly = 0f;
            boolean left = false;
            for (int p = 0; p < e.getPointerCount(); p++) {
                boolean lifted = (action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_CANCEL
                        || (action == MotionEvent.ACTION_POINTER_UP && p == ai));
                int id = e.getPointerId(p);
                if (lifted || id == mTogPointer) continue;
                float x = e.getX(p), y = e.getY(p);
                if (id == mStickPointer) {
                    float dx = (x - mStickX) / (mStickR * 0.8f), dy = (y - mStickY) / (mStickR * 0.8f);
                    float m = (float) Math.hypot(dx, dy);
                    if (m > 1f) { dx /= m; dy /= m; }
                    mKnobX = dx; mKnobY = dy;
                    stick(1, true, dx, dy);
                    invalidate();
                    continue;
                }
                hit(x, y, now);
                float dx = x - mPadX, dy = y - mPadY, dist = (float) Math.hypot(dx, dy);
                if (dist < mPadR * 1.3f && dist > mPadR * 0.15f) {
                    float m = Math.min(1f, dist / (mPadR * 0.7f));
                    lx = dx / dist * m; ly = dy / dist * m; left = true;
                }
            }
            if (left) stick(0, true, lx, ly);
            else if (mLeftHeld) stick(0, false, 0f, 0f);
            mLeftHeld = left;
            apply(now);
        }
        if (togUp) cycleMode();
        // with the pad off, touches away from the toggle are not ours
        return mShowPad || mTogPointer >= 0 || togUp;
    }

    private void hit(float x, float y, java.util.Set<Integer> out) {
        float dx = x - mPadX, dy = y - mPadY;
        float dist = (float) Math.hypot(dx, dy);
        if (dist < mPadR * 1.3f && dist > mPadR * 0.15f) {           // d-pad: 8 directions
            double a = Math.atan2(dy, dx);                             // 0 = right, +90 = down
            for (int k = 0; k < 4; k++) {
                double diff = Math.abs(Math.IEEEremainder(a - k * Math.PI / 2, 2 * Math.PI));
                if (diff < Math.PI * 3 / 8) out.add(DPAD[k]);
            }
            return;
        }
        for (Button b : mButtons) {
            float rx = b.round ? b.r * 1.25f : b.r * 1.9f, ry = b.round ? b.r * 1.25f : b.r * 1.2f;
            float nx = (x - b.cx) / rx, ny = (y - b.cy) / ry;
            if (nx * nx + ny * ny <= 1f) out.add(b.key);
        }
    }

    private void apply(java.util.Set<Integer> now) {
        boolean changed = false;
        for (Integer k : now) if (!mDown.contains(k)) { SDLActivity.onNativeKeyDown(k); changed = true; }
        for (Integer k : mDown) if (!now.contains(k)) { SDLActivity.onNativeKeyUp(k); changed = true; }
        mDown.clear();
        mDown.addAll(now);
        if (changed) invalidate();
    }

    void releaseAll() {
        apply(new java.util.HashSet<Integer>());
        if (mStickPointer >= 0 || mKnobX != 0f || mKnobY != 0f) { mStickPointer = -1; mKnobX = mKnobY = 0f; stick(1, false, 0f, 0f); }
        if (mLeftHeld) { mLeftHeld = false; stick(0, false, 0f, 0f); }
    }
}
