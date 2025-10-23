// Example Android Activity for ImGui UI Integration
// Package name should match your app's package
package com.example.imguidemo;

import android.app.Activity;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.View;
import android.view.WindowManager;

import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

public class MainActivity extends Activity {
    private GLSurfaceView mGLSurfaceView;
    private ImGuiRenderer mRenderer;

    // Load native library
    static {
        System.loadLibrary("imgui_android");
    }

    // Native methods
    private native boolean nativeInit(int width, int height, float dpiScale);
    private native void nativeRender();
    private native void nativeShutdown();
    private native void nativeToggleUI();
    private native void nativeTouchEvent(int action, float x, float y);
    private native void nativeResize(int width, int height);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        
        // Keep screen on
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        
        // Create OpenGL ES 3.0 surface
        mGLSurfaceView = new GLSurfaceView(this);
        mGLSurfaceView.setEGLContextClientVersion(3);
        
        // Set renderer
        mRenderer = new ImGuiRenderer();
        mGLSurfaceView.setRenderer(mRenderer);
        
        // Optional: Set render mode to continuous or on-demand
        mGLSurfaceView.setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);
        
        setContentView(mGLSurfaceView);
        
        // Add a floating button to toggle UI
        addToggleButton();
    }
    
    private void addToggleButton() {
        // Create a simple floating button to toggle UI
        // In production, you might want to use a FloatingActionButton
        android.widget.Button toggleButton = new android.widget.Button(this);
        toggleButton.setText("Toggle UI");
        toggleButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                nativeToggleUI();
            }
        });
        
        // Add button to a FrameLayout overlay
        android.widget.FrameLayout frameLayout = new android.widget.FrameLayout(this);
        frameLayout.addView(mGLSurfaceView);
        
        android.widget.FrameLayout.LayoutParams params = new android.widget.FrameLayout.LayoutParams(
            android.widget.FrameLayout.LayoutParams.WRAP_CONTENT,
            android.widget.FrameLayout.LayoutParams.WRAP_CONTENT
        );
        params.gravity = android.view.Gravity.BOTTOM | android.view.Gravity.END;
        params.setMargins(16, 16, 16, 16);
        toggleButton.setLayoutParams(params);
        
        frameLayout.addView(toggleButton);
        setContentView(frameLayout);
    }

    @Override
    protected void onPause() {
        super.onPause();
        mGLSurfaceView.onPause();
    }

    @Override
    protected void onResume() {
        super.onResume();
        mGLSurfaceView.onResume();
    }

    @Override
    protected void onDestroy() {
        nativeShutdown();
        super.onDestroy();
    }

    // OpenGL Renderer
    private class ImGuiRenderer implements GLSurfaceView.Renderer {
        private boolean mInitialized = false;

        @Override
        public void onSurfaceCreated(GL10 gl, EGLConfig config) {
            // Surface created, will initialize in onSurfaceChanged when we have dimensions
        }

        @Override
        public void onSurfaceChanged(GL10 gl, int width, int height) {
            if (!mInitialized) {
                // Get DPI scale
                float dpiScale = getResources().getDisplayMetrics().density;
                
                // Initialize native ImGui
                mInitialized = nativeInit(width, height, dpiScale);
                if (!mInitialized) {
                    throw new RuntimeException("Failed to initialize ImGui");
                }
            } else {
                // Handle resize
                nativeResize(width, height);
            }
        }

        @Override
        public void onDrawFrame(GL10 gl) {
            if (mInitialized) {
                nativeRender();
            }
        }
    }

    // Handle touch events (optional, for direct touch handling)
    @Override
    public boolean onTouchEvent(android.view.MotionEvent event) {
        int action = event.getActionMasked();
        float x = event.getX();
        float y = event.getY();
        
        // Convert Android MotionEvent action to simpler format
        int simpleAction = 0; // ACTION_DOWN
        switch (action) {
            case android.view.MotionEvent.ACTION_DOWN:
                simpleAction = 0;
                break;
            case android.view.MotionEvent.ACTION_UP:
                simpleAction = 1;
                break;
            case android.view.MotionEvent.ACTION_MOVE:
                simpleAction = 2;
                break;
        }
        
        nativeTouchEvent(simpleAction, x, y);
        return true;
    }
}
