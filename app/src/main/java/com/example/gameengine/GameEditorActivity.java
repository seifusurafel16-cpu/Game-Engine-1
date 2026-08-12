package com.example.gameengine;

import android.annotation.SuppressLint;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.widget.Button;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ListView;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.TextView;
import android.widget.ArrayAdapter;
import androidx.appcompat.app.AppCompatActivity;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;
import java.util.ArrayList;
import java.util.List;

public class GameEditorActivity extends AppCompatActivity {
    static {
        System.loadLibrary("gameengine_native");
    }

    private GameSurfaceView glSurfaceView;
    private ListView hierarchyListView;
    private LinearLayout inspectorPanel;
    private EditText selectedNodeNameField;
    private SeekBar posXBar, posYBar, posZBar;
    private SeekBar rotXBar, rotYBar, rotZBar;
    private SeekBar scaleXBar, scaleYBar, scaleZBar;
    private TextView posXVal, posYVal, posZVal;
    private TextView rotXVal, rotYVal, rotZVal;
    private TextView scaleXVal, scaleYVal, scaleZVal;
    private Button addNodeBtn, deleteNodeBtn, saveSceneBtn, openSceneBtn, playBtn, stopBtn;
    private ArrayAdapter<String> hierarchyAdapter;
    private List<String> nodeList;
    private String selectedNodeName = "";
    private boolean isPlaying = false;

    @SuppressLint("ClickableViewAccessibility")
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_game_editor);

        // Create main layout
        LinearLayout mainLayout = new LinearLayout(this);
        mainLayout.setOrientation(LinearLayout.HORIZONTAL);
        mainLayout.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.MATCH_PARENT
        ));

        // Left panel: Hierarchy
        LinearLayout leftPanel = createLeftPanel();
        leftPanel.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.MATCH_PARENT, 0.25f
        ));
        mainLayout.addView(leftPanel);

        // Center panel: Viewport
        LinearLayout centerPanel = createCenterPanel();
        centerPanel.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.MATCH_PARENT, 0.5f
        ));
        mainLayout.addView(centerPanel);

        // Right panel: Inspector
        LinearLayout rightPanel = createRightPanel();
        rightPanel.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.MATCH_PARENT, 0.25f
        ));
        mainLayout.addView(rightPanel);

        setContentView(mainLayout);

        initializeNodeList();
        nativeEditorOnCreate();
    }

    private LinearLayout createLeftPanel() {
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setPadding(8, 8, 8, 8);

        TextView title = new TextView(this);
        title.setText("Scene Hierarchy");
        title.setTextSize(16);
        panel.addView(title);

        nodeList = new ArrayList<>();
        nodeList.add("MainScene");
        nodeList.add("  Camera3D");
        nodeList.add("  DirectionalLight");
        nodeList.add("  Cube");
        nodeList.add("  Ground");

        hierarchyAdapter = new ArrayAdapter<>(this, android.R.layout.simple_list_item_1, nodeList);
        hierarchyListView = new ListView(this);
        hierarchyListView.setAdapter(hierarchyAdapter);
        hierarchyListView.setOnItemClickListener((parent, view, position, id) -> {
            selectedNodeName = nodeList.get(position).trim();
            updateInspector();
        });
        panel.addView(hierarchyListView, new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, 0, 1.0f
        ));

        addNodeBtn = new Button(this);
        addNodeBtn.setText("+ Add Node");
        addNodeBtn.setOnClickListener(v -> showAddNodeDialog());
        panel.addView(addNodeBtn);

        deleteNodeBtn = new Button(this);
        deleteNodeBtn.setText("- Delete Node");
        deleteNodeBtn.setOnClickListener(v -> deleteSelectedNode());
        panel.addView(deleteNodeBtn);

        return panel;
    }

    private LinearLayout createCenterPanel() {
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setPadding(8, 8, 8, 8);

        glSurfaceView = new GameSurfaceView(this);
        glSurfaceView.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, 0, 1.0f
        ));
        panel.addView(glSurfaceView);

        LinearLayout buttonLayout = new LinearLayout(this);
        buttonLayout.setOrientation(LinearLayout.HORIZONTAL);

        playBtn = new Button(this);
        playBtn.setText("Play");
        playBtn.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.WRAP_CONTENT, 0.5f
        ));
        playBtn.setOnClickListener(v -> playGame());
        buttonLayout.addView(playBtn);

        stopBtn = new Button(this);
        stopBtn.setText("Stop");
        stopBtn.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.WRAP_CONTENT, 0.5f
        ));
        stopBtn.setOnClickListener(v -> stopGame());
        buttonLayout.addView(stopBtn);

        panel.addView(buttonLayout);

        return panel;
    }

    private LinearLayout createRightPanel() {
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setPadding(8, 8, 8, 8);

        ScrollView scrollView = new ScrollView(this);
        LinearLayout inspectorContent = new LinearLayout(this);
        inspectorContent.setOrientation(LinearLayout.VERTICAL);

        TextView title = new TextView(this);
        title.setText("Inspector");
        title.setTextSize(16);
        inspectorContent.addView(title);

        selectedNodeNameField = new EditText(this);
        selectedNodeNameField.setHint("Node Name");
        selectedNodeNameField.setEnabled(false);
        inspectorContent.addView(selectedNodeNameField);

        // Position controls
        inspectorContent.addView(createLabel("Position"));
        inspectorContent.addView(createSliderControl("X:", (v) -> updateNodePosition()));
        inspectorContent.addView(createSliderControl("Y:", (v) -> updateNodePosition()));
        inspectorContent.addView(createSliderControl("Z:", (v) -> updateNodePosition()));

        // Rotation controls
        inspectorContent.addView(createLabel("Rotation"));
        inspectorContent.addView(createSliderControl("RX:", (v) -> updateNodeRotation()));
        inspectorContent.addView(createSliderControl("RY:", (v) -> updateNodeRotation()));
        inspectorContent.addView(createSliderControl("RZ:", (v) -> updateNodeRotation()));

        // Scale controls
        inspectorContent.addView(createLabel("Scale"));
        inspectorContent.addView(createSliderControl("SX:", (v) -> updateNodeScale()));
        inspectorContent.addView(createSliderControl("SY:", (v) -> updateNodeScale()));
        inspectorContent.addView(createSliderControl("SZ:", (v) -> updateNodeScale()));

        LinearLayout saveOpenLayout = new LinearLayout(this);
        saveOpenLayout.setOrientation(LinearLayout.HORIZONTAL);

        saveSceneBtn = new Button(this);
        saveSceneBtn.setText("Save");
        saveSceneBtn.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.WRAP_CONTENT, 0.5f
        ));
        saveSceneBtn.setOnClickListener(v -> saveScene());
        saveOpenLayout.addView(saveSceneBtn);

        openSceneBtn = new Button(this);
        openSceneBtn.setText("Open");
        openSceneBtn.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.WRAP_CONTENT, 0.5f
        ));
        openSceneBtn.setOnClickListener(v -> openScene());
        saveOpenLayout.addView(openSceneBtn);

        inspectorContent.addView(saveOpenLayout);

        scrollView.addView(inspectorContent);
        inspectorPanel = inspectorContent;
        panel.addView(scrollView);

        return panel;
    }

    private TextView createLabel(String text) {
        TextView label = new TextView(this);
        label.setText(text);
        label.setTextSize(14);
        label.setPadding(0, 8, 0, 4);
        return label;
    }

    private LinearLayout createSliderControl(String label, SeekBar.OnSeekBarChangeListener listener) {
        LinearLayout layout = new LinearLayout(this);
        layout.setOrientation(LinearLayout.HORIZONTAL);
        layout.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
        ));

        TextView labelView = new TextView(this);
        labelView.setText(label);
        labelView.setLayoutParams(new LinearLayout.LayoutParams(
                40, LinearLayout.LayoutParams.WRAP_CONTENT
        ));
        layout.addView(labelView);

        SeekBar seekBar = new SeekBar(this);
        seekBar.setMax(360);
        seekBar.setProgress(180);
        seekBar.setOnSeekBarChangeListener(listener);
        seekBar.setLayoutParams(new LinearLayout.LayoutParams(
                0, LinearLayout.LayoutParams.WRAP_CONTENT, 1.0f
        ));
        layout.addView(seekBar);

        TextView valueView = new TextView(this);
        valueView.setText("0");
        valueView.setLayoutParams(new LinearLayout.LayoutParams(
                40, LinearLayout.LayoutParams.WRAP_CONTENT
        ));
        layout.addView(valueView);

        return layout;
    }

    private void initializeNodeList() {
        // Initialize from native scene
    }

    private void updateInspector() {
        if (!selectedNodeName.isEmpty()) {
            selectedNodeNameField.setText(selectedNodeName);
        }
    }

    private void updateNodePosition() {
        if (!selectedNodeName.isEmpty()) {
            float x = 0, y = 0, z = 0;
            nativeEditorSetNodePosition(selectedNodeName, x, y, z);
            nativeEditorOnFrame();
        }
    }

    private void updateNodeRotation() {
        if (!selectedNodeName.isEmpty()) {
            float rx = 0, ry = 0, rz = 0;
            nativeEditorSetNodeRotation(selectedNodeName, rx, ry, rz);
            nativeEditorOnFrame();
        }
    }

    private void updateNodeScale() {
        if (!selectedNodeName.isEmpty()) {
            float sx = 1, sy = 1, sz = 1;
            nativeEditorSetNodeScale(selectedNodeName, sx, sy, sz);
            nativeEditorOnFrame();
        }
    }

    private void showAddNodeDialog() {
        // TODO: Show dialog to add new node
    }

    private void deleteSelectedNode() {
        if (!selectedNodeName.isEmpty()) {
            nodeList.remove(selectedNodeName);
            hierarchyAdapter.notifyDataSetChanged();
            selectedNodeName = "";
            updateInspector();
        }
    }

    private void saveScene() {
        // TODO: Save scene to file
    }

    private void openScene() {
        // TODO: Open scene from file
    }

    private void playGame() {
        isPlaying = true;
        playBtn.setEnabled(false);
        stopBtn.setEnabled(true);
    }

    private void stopGame() {
        isPlaying = false;
        playBtn.setEnabled(true);
        stopBtn.setEnabled(false);
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (glSurfaceView != null) {
            glSurfaceView.onResume();
        }
    }

    @Override
    protected void onPause() {
        if (glSurfaceView != null) {
            glSurfaceView.onPause();
        }
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        nativeEditorOnDestroy();
        super.onDestroy();
    }

    private static class GameSurfaceView extends GLSurfaceView {
        public GameSurfaceView(GameEditorActivity activity) {
            super(activity);
            setEGLContextClientVersion(3);
            setPreserveEGLContextOnPause(true);
            setRenderer(new GameRenderer(activity));
            setRenderMode(RENDERMODE_CONTINUOUSLY);
        }
    }

    private static class GameRenderer implements GLSurfaceView.Renderer {
        private final GameEditorActivity activity;

        GameRenderer(GameEditorActivity activity) {
            this.activity = activity;
        }

        @Override
        public void onSurfaceCreated(GL10 gl, EGLConfig config) {
            activity.nativeEditorOnCreate();
        }

        @Override
        public void onSurfaceChanged(GL10 gl, int width, int height) {
            activity.nativeEditorOnSurfaceChanged(width, height);
        }

        @Override
        public void onDrawFrame(GL10 gl) {
            activity.nativeEditorOnFrame();
        }
    }

    // JNI methods
    private native void nativeEditorOnCreate();
    private native void nativeEditorOnDestroy();
    private native void nativeEditorOnSurfaceChanged(int width, int height);
    private native void nativeEditorOnFrame();
    private native void nativeEditorSetNodePosition(String nodeName, float x, float y, float z);
    private native void nativeEditorSetNodeRotation(String nodeName, float rx, float ry, float rz);
    private native void nativeEditorSetNodeScale(String nodeName, float sx, float sy, float sz);
}
