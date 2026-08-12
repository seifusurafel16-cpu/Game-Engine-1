package com.example.gameengine;

import android.annotation.SuppressLint;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.View;
import android.widget.FrameLayout;

import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {
    static {
        System.loadLibrary("gameengine_native");
    }

    private GameEngineSurfaceView glSurfaceView;

    @SuppressLint("ClickableViewAccessibility")
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        FrameLayout root = new FrameLayout(this);
        glSurfaceView = new GameEngineSurfaceView(this);
        root.addView(glSurfaceView);
        setContentView(root);

        glSurfaceView.setOnTouchListener((v, event) -> {
            int action = event.getActionMasked();
            float x = event.getX();
            float y = event.getY();

            switch (action) {
                case MotionEvent.ACTION_DOWN:
                    nativeOnTouch(0, x, y, true);
                    break;
                case MotionEvent.ACTION_MOVE:
                    nativeOnTouch(1, x, y, true);
                    break;
                case MotionEvent.ACTION_UP:
                case MotionEvent.ACTION_CANCEL:
                    nativeOnTouch(2, x, y, false);
                    break;
                default:
                    break;
            }
            return true;
        });

        nativeOnCreate();
    }

    @Override
    protected void onResume() {
        super.onResume();
        glSurfaceView.onResume();
        nativeOnResume();
    }

    @Override
    protected void onPause() {
        nativeOnPause();
        glSurfaceView.onPause();
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        nativeOnDestroy();
        super.onDestroy();
    }

    private static class GameEngineSurfaceView extends GLSurfaceView {
        public GameEngineSurfaceView(MainActivity activity) {
            super(activity);
            setEGLContextClientVersion(3);
            setPreserveEGLContextOnPause(true);
            setRenderer(new GameRenderer(activity));
            setRenderMode(RENDERMODE_CONTINUOUSLY);
        }
    }

    private static class GameRenderer implements GLSurfaceView.Renderer {
        private final MainActivity activity;

        GameRenderer(MainActivity activity) {
            this.activity = activity;
        }

        @Override
        public void onSurfaceCreated(javax.microedition.khronos.opengles.GL10 gl, javax.microedition.khronos.egl.EGLConfig config) {
            activity.nativeOnSurfaceCreated();
        }

        @Override
        public void onSurfaceChanged(javax.microedition.khronos.opengles.GL10 gl, int width, int height) {
            activity.nativeOnSurfaceChanged(width, height);
        }

        @Override
        public void onDrawFrame(javax.microedition.khronos.opengles.GL10 gl) {
            activity.nativeOnFrame();
        }
    }

    private native void nativeOnCreate();
    private native void nativeOnResume();
    private native void nativeOnPause();
    private native void nativeOnDestroy();
    private native void nativeOnSurfaceCreated();
    private native void nativeOnSurfaceChanged(int width, int height);
    private native void nativeOnFrame();
    private native void nativeOnTouch(int type, float x, float y, boolean pressed);
}
