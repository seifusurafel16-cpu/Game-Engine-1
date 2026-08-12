# Quick Start Guide - Game Engine 1

## 1. Prerequisites
- Android SDK (API 34+)
- Android NDK 26.1+
- Gradle 9.4
- Java 11+
- Linux/macOS/Windows with WSL

## 2. One-Line Setup
```bash
export ANDROID_SDK_ROOT=/path/to/sdk && \
export ANDROID_HOME=/path/to/sdk && \
echo "sdk.dir=$ANDROID_SDK_ROOT" > local.properties
```

## 3. Build APK (30 seconds)
```bash
cd /workspaces/Game-Engine-1
gradle app:assembleDebug
```

✅ Output: `app/build/outputs/apk/debug/app-debug.apk` (7.1 MB)

## 4. Deploy to Device
```bash
adb install app/build/outputs/apk/debug/app-debug.apk
adb shell am start -n com.example.gameengine/.MainActivity
```

## 5. Create Your First Game Object

In `app/src/main/cpp/engine/Engine.cpp`, modify the constructor:

```cpp
Engine::Engine() : /* ... */ {
    application_.initialize();
    graphics_.initialize();
    
    // Add a red square sprite
    auto sprite = std::make_shared<Sprite>(Vec3(0.0f, 0.0f, 0.0f));
    sprite->setSize(100.0f, 100.0f);
    sprite->setColor(1.0f, 0.0f, 0.0f, 1.0f);  // Red
    scene_.addGameObject(sprite);
    
    __android_log_print(ANDROID_LOG_INFO, kTag, "Engine initialized");
}
```

Rebuild and deploy to see your sprite!

## 6. Handle Touch Input

```cpp
void Engine::update() {
    time_.update();
    scene_.update(time_.deltaTime());
    graphics_.camera().update();
    
    // Move sprite to touch location
    auto& sprites = scene_.objects_;  // Access scene objects
    if (!sprites.empty() && input_.isPressed()) {
        sprites[0]->setPosition(Vec3(input_.pointerX(), input_.pointerY(), 0.0f));
    }
}
```

## 7. Next Steps
- Read [ENGINE_DOCUMENTATION.md](ENGINE_DOCUMENTATION.md) for full API
- Extend `GameObject` for custom game logic
- Add shaders via `ResourceManager`
- Implement collision detection
- Add physics

## 8. Common Tasks

### Add Text/UI
- Create custom GameObject that renders text using OpenGL

### Add Sprites from Files
- Extend AssetManager with texture loading (use stb_image)
- Implement sprite batching in Renderer

### Add Sound
- Integrate OpenSL ES for audio playback

### Physics
- Implement Box2D or Bullet physics integration

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Build fails | Check SDK path: `echo $ANDROID_SDK_ROOT` |
| App crashes on start | Check logcat: `adb logcat \| grep GameEngine` |
| No graphics visible | Verify OpenGL ES 3.0 on device: `adb shell getprop ro.opengles.version` |
| Touch input not working | Check input dispatch in MainActivity.java |

## File Locations
- **Engine code**: `app/src/main/cpp/engine/`
- **JNI bridge**: `app/src/main/cpp/native-lib.cpp`
- **Java entry**: `app/src/main/java/com/example/gameengine/MainActivity.java`
- **CMake config**: `app/src/main/cpp/CMakeLists.txt`
- **Built APK**: `app/build/outputs/apk/debug/app-debug.apk`

---
**Ready to develop!** 🚀
