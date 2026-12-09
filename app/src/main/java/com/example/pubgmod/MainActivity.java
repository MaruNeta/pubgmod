package com.example.pubgmod;
import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
public class MainActivity extends Activity {
    static {
        try { System.loadLibrary("pubg"); } catch (UnsatisfiedLinkError e) { e.printStackTrace(); }
    }
    public native void initMod();
    public native int getPlayerCount();
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        startService(new Intent(this, OverlayService.class));
        finish();
    }
}
