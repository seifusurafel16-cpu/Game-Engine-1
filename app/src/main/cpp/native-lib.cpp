#include <jni.h>
#include <android/log.h>
#include <android/native_window.h>
#include <GLES3/gl3.h>

#include "engine/Engine.h"
#include "engine/Renderer.h"
#include "engine/Input.h"

namespace {
    Engine* gEngine = nullptr;
    JavaVM* gVm = nullptr;

    constexpr const char* kTag = "GameEngineNative";
}

extern "C" {

jint JNI_OnLoad(JavaVM* vm, void*) {
    gVm = vm;
    return JNI_VERSION_1_6;
}

void JNI_OnUnload(JavaVM*, void*) {
    gEngine = nullptr;
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnCreate(JNIEnv*, jobject) {
    if (gEngine == nullptr) {
        gEngine = new Engine();
    }
    __android_log_print(ANDROID_LOG_INFO, kTag, "nativeOnCreate");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnResume(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        gEngine->resume();
    }
    __android_log_print(ANDROID_LOG_INFO, kTag, "nativeOnResume");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnPause(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        gEngine->pause();
    }
    __android_log_print(ANDROID_LOG_INFO, kTag, "nativeOnPause");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnDestroy(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        delete gEngine;
        gEngine = nullptr;
    }
    __android_log_print(ANDROID_LOG_INFO, kTag, "nativeOnDestroy");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnSurfaceCreated(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        gEngine->initializeRenderer();
    }
    __android_log_print(ANDROID_LOG_INFO, kTag, "nativeOnSurfaceCreated");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnSurfaceChanged(JNIEnv*, jobject, jint width, jint height) {
    if (gEngine != nullptr) {
        gEngine->resize(width, height);
    }
    __android_log_print(ANDROID_LOG_INFO, kTag, "nativeOnSurfaceChanged %d x %d", width, height);
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnFrame(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        gEngine->update();
        gEngine->render();
    }
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_MainActivity_nativeOnTouch(JNIEnv*, jobject, jint type, jfloat x, jfloat y, jboolean pressed) {
    if (gEngine == nullptr) {
        return;
    }

    InputEvent event;
    event.type = static_cast<InputType>(type);
    event.x = x;
    event.y = y;
    event.pressed = pressed;
    gEngine->getInput().handleEvent(event);
}

}
