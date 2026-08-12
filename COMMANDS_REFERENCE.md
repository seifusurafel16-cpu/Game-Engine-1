# Command Reference - Game Engine 1

## Building

### Quick Build (Debug APK)
```bash
cd /workspaces/Game-Engine-1
export ANDROID_SDK_ROOT=/path/to/android/sdk
export ANDROID_HOME=$ANDROID_SDK_ROOT
echo "sdk.dir=$ANDROID_SDK_ROOT" > local.properties
gradle app:assembleDebug
```

### Clean Build
```bash
gradle clean && gradle app:assembleDebug
```

### Build with Verbose Output
```bash
gradle app:assembleDebug --console=plain -v
```

### Build Specific ABI Only
```bash
gradle app:assembleDebug -PabiFilters=arm64-v8a
```

---

## Deployment

### Install APK on Device
```bash
adb install app/build/outputs/apk/debug/app-debug.apk
```

### Reinstall (Replace)
```bash
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

### Launch Application
```bash
adb shell am start -n com.example.gameengine/.MainActivity
```

### Uninstall App
```bash
adb uninstall com.example.gameengine
```

---

## Debugging

### View Engine Logs
```bash
adb logcat | grep "GameEngine"
```

### View All Native Logs
```bash
adb logcat | grep "gameengine_native"
```

### Clear Logcat
```bash
adb logcat -c
```

### Save Logs to File
```bash
adb logcat > engine_logs.txt
```

### Filter by Specific Tag
```bash
adb logcat -s "GameEngineNative"
```

---

## Device Info

### List Connected Devices
```bash
adb devices
```

### Get Device API Level
```bash
adb shell getprop ro.build.version.sdk
```

### Check OpenGL ES Version
```bash
adb shell getprop ro.opengles.version
```

### Get Device Info
```bash
adb shell getprop | grep model
```

---

## Gradle Tasks

### List All Available Tasks
```bash
gradle tasks
```

### Build Debug Variant
```bash
gradle assembleDebug
```

### Build Release Variant
```bash
gradle assembleRelease
```

### Run Unit Tests
```bash
gradle test
```

### Generate Android Manifest
```bash
gradle processDebugManifest
```

### Compile C++ Only
```bash
gradle app:configureCMakeDebug
gradle app:buildCMakeDebug
```

---

## CMake Commands

### Configure CMake (Manual)
```bash
cd app/.cxx/Debug/[hash]/arm64-v8a
cmake /path/to/CMakeLists.txt
```

### Build with Ninja (Manual)
```bash
cd app/.cxx/Debug/[hash]/arm64-v8a
ninja gameengine_native
```

---

## File Management

### Copy APK to Local Machine
```bash
adb pull app/build/outputs/apk/debug/app-debug.apk ~/Desktop/
```

### Push File to Device
```bash
adb push local_file.txt /sdcard/
```

### List Device Storage
```bash
adb shell ls -la /sdcard/
```

---

## Development Workflow

### Setup Environment (One-Time)
```bash
export ANDROID_SDK_ROOT=/path/to/sdk
export ANDROID_HOME=$ANDROID_SDK_ROOT
```

### Daily Development Loop
```bash
# Edit code
# ... make changes to Engine.cpp, Sprite.h, etc ...

# Build
gradle app:assembleDebug

# Deploy
adb install -r app/build/outputs/apk/debug/app-debug.apk

# Test
adb shell am start -n com.example.gameengine/.MainActivity

# Debug
adb logcat | grep GameEngine
```

### Fast Rebuild (After C++ Changes)
```bash
# Rebuild only native code
gradle app:configureCMakeDebug app:buildCMakeDebug

# Then reassemble
gradle app:assembleDebug
```

---

## Troubleshooting Commands

### Check Gradle Configuration
```bash
gradle app:properties
```

### Verify NDK Installation
```bash
ls $ANDROID_SDK_ROOT/ndk/26.1.10909125/
```

### Check Keystore
```bash
keytool -list -v -keystore app/debug.keystore -storepass android -keypass android
```

### View APK Contents
```bash
unzip -l app/build/outputs/apk/debug/app-debug.apk
```

### Extract APK
```bash
unzip app/build/outputs/apk/debug/app-debug.apk -d extracted/
```

### Check Logcat Buffer
```bash
adb logcat -g
```

### Clear App Data
```bash
adb shell pm clear com.example.gameengine
```

---

## Git Commands (If Using Version Control)

### Initialize Git
```bash
git init
git add .
git commit -m "Initial game engine commit"
```

### Check Status
```bash
git status
```

### View Diff
```bash
git diff app/src/main/cpp/engine/Engine.cpp
```

### View Commit History
```bash
git log --oneline
```

---

## Performance Profiling

### Measure Build Time
```bash
gradle app:assembleDebug --profile
```

### View Build Report
```bash
# Opens build/reports/profile/profile-{timestamp}.html
open build/reports/profile/profile-*.html
```

### CPU Profiling (Android Studio)
```bash
# Use Android Profiler in Android Studio
# Or via terminal:
adb shell am profile start --sampling 1000 com.example.gameengine
adb shell am profile stop
```

---

## Documentation

### View Engine API
```bash
cat ENGINE_DOCUMENTATION.md
```

### View Quick Start
```bash
cat QUICKSTART.md
```

### View Project Completion
```bash
cat PROJECT_COMPLETION.md
```

---

## Common Issues & Fixes

### Build Fails - SDK Not Found
```bash
echo "sdk.dir=/path/to/sdk" > local.properties
```

### Build Fails - NDK Not Found
Check: `$ANDROID_SDK_ROOT/ndk/` folder

### App Crashes on Start
```bash
adb logcat | grep "FATAL\|ERROR\|Exception"
```

### No Graphics Displayed
Check: `adb shell getprop ro.opengles.version` (should be 196608 or higher)

### Touch Input Not Working
Check: `adb logcat | grep "nativeOnTouch"`

---

## References

- Android Developer Docs: https://developer.android.com
- OpenGL ES 3.0: https://www.khronos.org/opengles/
- Android NDK: https://developer.android.com/ndk
- Gradle: https://gradle.org/

---

*Keep this reference handy for common development tasks!*
