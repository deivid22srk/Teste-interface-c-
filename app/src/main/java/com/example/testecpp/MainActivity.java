package com.example.testecpp;

import android.app.Activity;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.Window;
import android.view.WindowManager;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

public class MainActivity extends Activity {
    
    static {
        System.loadLibrary("testecpp");
    }

    private GLSurfaceView mGLView;

    @Override
    public void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        
        // Remove title bar
        this.requestWindowFeature(Window.FEATURE_NO_TITLE);
        
        // Remove notification bar
        this.getWindow().setFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN, WindowManager.LayoutParams.FLAG_FULLSCREEN);
        
        // Create OpenGL ES surface
        mGLView = new GLSurfaceView(this);
        mGLView.setEGLContextClientVersion(2);
        mGLView.setRenderer(new TesteCppRenderer());
        mGLView.setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);
        
        setContentView(mGLView);
    }

    @Override
    protected void onPause() {
        super.onPause();
        mGLView.onPause();
        nativePause();
    }

    @Override
    protected void onResume() {
        super.onResume();
        mGLView.onResume();
        nativeResume();
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        nativeDestroy();
    }

    // Native methods
    public native void nativeInit(int width, int height);
    public native void nativeRender();
    public native void nativePause();
    public native void nativeResume();
    public native void nativeDestroy();
    public native void nativeTouchEvent(int action, float x, float y);

    // Custom GLSurfaceView.Renderer
    private class TesteCppRenderer implements GLSurfaceView.Renderer {
        
        @Override
        public void onSurfaceCreated(GL10 gl, EGLConfig config) {
            // Surface created - native initialization will happen in onSurfaceChanged
        }

        @Override
        public void onSurfaceChanged(GL10 gl, int width, int height) {
            // Initialize native code with surface dimensions
            nativeInit(width, height);
        }

        @Override
        public void onDrawFrame(GL10 gl) {
            // Call native render method
            nativeRender();
        }
    }
}