package com.example.pubgmod;
import android.app.Service;
import android.content.Intent;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PixelFormat;
import android.os.IBinder;
import android.view.View;
import android.view.WindowManager;
public class OverlayService extends Service {
    private WindowManager wm;
    private View overlayView;
    private MainActivity core;
    @Override
    public IBinder onBind(Intent intent) { return null; }
    @Override
    public void onCreate() {
        super.onCreate();
        core = new MainActivity();
        wm = (WindowManager) getSystemService(WINDOW_SERVICE);
        overlayView = new View(this) {
            final Paint paint = new Paint();
            @Override
            protected void onDraw(Canvas c) {
                super.onDraw(c);
                paint.setColor(Color.RED);
                paint.setTextSize(40f);
                c.drawText("Players: " + core.getPlayerCount(), 50, 100, paint);
                invalidate();
            }
        };
        WindowManager.LayoutParams params = new WindowManager.LayoutParams(
            WindowManager.LayoutParams.MATCH_PARENT, WindowManager.LayoutParams.MATCH_PARENT,
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE | WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
            PixelFormat.TRANSLUCENT);
        wm.addView(overlayView, params);
        core.initMod();
    }
    @Override
    public int onStartCommand(Intent intent, int flags, int startId) { return START_STICKY; }
    @Override
    public void onDestroy() { super.onDestroy(); if (overlayView != null && wm != null) wm.removeView(overlayView); }
}
