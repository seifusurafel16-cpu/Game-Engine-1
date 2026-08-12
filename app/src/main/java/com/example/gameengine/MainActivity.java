package com.example.gameengine;

import android.content.Intent;
import android.os.Bundle;
import android.widget.Button;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {
    static {
        System.loadLibrary("gameengine_native");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        Button editorBtn = findViewById(R.id.btn_editor);
        Button playBtn = findViewById(R.id.btn_play);

        editorBtn.setOnClickListener(v -> {
            Intent intent = new Intent(MainActivity.this, GameEditorActivity.class);
            startActivity(intent);
        });

        playBtn.setOnClickListener(v -> {
            Intent intent = new Intent(MainActivity.this, GamePlayerActivity.class);
            startActivity(intent);
        });
    }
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
