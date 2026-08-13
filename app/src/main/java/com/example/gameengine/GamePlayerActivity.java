package com.example.gameengine;

import android.annotation.SuppressLint;
import android.content.Context;
import android.content.res.Configuration;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.MotionEvent;
import android.widget.FrameLayout;
import androidx.appcompat.app.AppCompatActivity;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

public class GamePlayerActivity extends AppCompatActivity implements SensorEventListener {
    static {
        System.loadLibrary("gameengine_native");
    }

    private GameSurfaceView glSurfaceView;
    private SensorManager sensorManager;
    private Sensor accelerometer;
    private Sensor gyroscope;

    @SuppressLint("ClickableViewAccessibility")
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        FrameLayout root = new FrameLayout(this);
        glSurfaceView = new GameSurfaceView(this);
        root.addView(glSurfaceView);
        setContentView(root);

        glSurfaceView.setOnTouchListener((v, event) -> {
            int action = event.getActionMasked();
            int pointerId = event.getPointerId(event.getActionIndex());
            float x = event.getX();
            float y = event.getY();

            nativeOnTouch(pointerId, x, y, action);
            return true;
        });

        sensorManager = (SensorManager) getSystemService(Context.SENSOR_SERVICE);
        if (sensorManager != null) {
            accelerometer = sensorManager.getDefaultSensor(Sensor.TYPE_ACCELEROMETER);
            gyroscope = sensorManager.getDefaultSensor(Sensor.TYPE_GYROSCOPE);
        }

        nativeOnCreate();
    }

    @Override
    protected void onResume() {
        super.onResume();
        glSurfaceView.onResume();
        if (sensorManager != null) {
            if (accelerometer != null)
                sensorManager.registerListener(this, accelerometer, SensorManager.SENSOR_DELAY_GAME);
            if (gyroscope != null)
                sensorManager.registerListener(this, gyroscope, SensorManager.SENSOR_DELAY_GAME);
        }
    }

    @Override
    protected void onPause() {
        if (sensorManager != null) {
            sensorManager.unregisterListener(this);
        }
        glSurfaceView.onPause();
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        nativeOnDestroy();
        super.onDestroy();
    }

    @Override
    public void onSensorChanged(SensorEvent event) {
        if (event.sensor.getType() == Sensor.TYPE_ACCELEROMETER) {
            float x = event.values[0];
            float y = event.values[1];
            float z = event.values[2];
            nativeOnMotion(x, y, z, 0, 0, 0);
        } else if (event.sensor.getType() == Sensor.TYPE_GYROSCOPE) {
            float x = event.values[0];
            float y = event.values[1];
            float z = event.values[2];
            nativeOnMotion(0, 0, 0, x, y, z);
        }
    }

    @Override
    public void onAccuracyChanged(Sensor sensor, int accuracy) {
    }

    private static class GameSurfaceView extends GLSurfaceView {
        public GameSurfaceView(GamePlayerActivity activity) {
            super(activity);
            setEGLContextClientVersion(3);
            setPreserveEGLContextOnPause(true);
            setRenderer(new GameRenderer(activity));
            setRenderMode(RENDERMODE_CONTINUOUSLY);
        }
    }

    private static class GameRenderer implements GLSurfaceView.Renderer {
        private final GamePlayerActivity activity;

        GameRenderer(GamePlayerActivity activity) {
            this.activity = activity;
        }

        @Override
        public void onSurfaceCreated(GL10 gl, EGLConfig config) {
            activity.nativeOnSurfaceCreated();
        }

        @Override
        public void onSurfaceChanged(GL10 gl, int width, int height) {
            activity.nativeOnSurfaceChanged(width, height);
        }

        @Override
        public void onDrawFrame(GL10 gl) {
            activity.nativeOnFrame();
        }
    }

    // JNI methods
    private native void nativeOnCreate();
    private native void nativeOnDestroy();
    private native void nativeOnSurfaceCreated();
    private native void nativeOnSurfaceChanged(int width, int height);
    private native void nativeOnFrame();
    private native void nativeOnTouch(int pointerId, float x, float y, int action);
    private native void nativeOnMotion(float ax, float ay, float az, float gx, float gy, float gz);
}
