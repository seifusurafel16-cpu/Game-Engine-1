#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include "engine/Engine.h"
#include "engine/Input.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "GameEngineNative", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "GameEngineNative", __VA_ARGS__)

namespace {
    GameEngine::Engine* gEngine = nullptr;
    JavaVM* gVm = nullptr;
}

extern "C" {

jint JNI_OnLoad(JavaVM* vm, void*) {
    gVm = vm;
    LOGI("JNI_OnLoad");
    return JNI_VERSION_1_6;
}

void JNI_OnUnload(JavaVM*, void*) {
    gEngine = nullptr;
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GamePlayerActivity_nativeOnCreate(JNIEnv*, jobject) {
    if (gEngine == nullptr) {
        gEngine = new GameEngine::Engine();
        gEngine->createDefaultScene();
    }
    LOGI("nativeOnCreate");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GamePlayerActivity_nativeOnDestroy(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        delete gEngine;
        gEngine = nullptr;
    }
    LOGI("nativeOnDestroy");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GamePlayerActivity_nativeOnSurfaceCreated(JNIEnv*, jobject) {
    LOGI("nativeOnSurfaceCreated");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GamePlayerActivity_nativeOnSurfaceChanged(JNIEnv*, jobject, jint width, jint height) {
    if (gEngine != nullptr) {
        gEngine->initialize(width, height);
    }
    LOGI("nativeOnSurfaceChanged %d x %d", width, height);
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GamePlayerActivity_nativeOnFrame(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        gEngine->update();
        gEngine->render();
    }
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GamePlayerActivity_nativeOnTouch(JNIEnv*, jobject, jint pointerId, jfloat x, jfloat y, jint action) {
    if (gEngine == nullptr) return;
    
    auto& inputMgr = GameEngine::InputManager::getInstance();
    switch (action) {
        case 0: // ACTION_DOWN
            inputMgr.onTouchDown(pointerId, x, y);
            break;
        case 1: // ACTION_MOVE
            inputMgr.onTouchMove(pointerId, x, y);
            break;
        case 2: // ACTION_UP
            inputMgr.onTouchUp(pointerId, x, y);
            break;
    }
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GamePlayerActivity_nativeOnMotion(JNIEnv*, jobject, jfloat ax, jfloat ay, jfloat az, jfloat gx, jfloat gy, jfloat gz) {
    auto& inputMgr = GameEngine::InputManager::getInstance();
    inputMgr.onMotion(GameEngine::vec3(ax, ay, az), GameEngine::vec3(gx, gy, gz));
}

// Editor-specific JNI calls
JNIEXPORT void JNICALL
Java_com_example_gameengine_GameEditorActivity_nativeEditorOnCreate(JNIEnv*, jobject) {
    if (gEngine == nullptr) {
        gEngine = new GameEngine::Engine();
        gEngine->createDefaultScene();
    }
    LOGI("nativeEditorOnCreate");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GameEditorActivity_nativeEditorOnDestroy(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        delete gEngine;
        gEngine = nullptr;
    }
    LOGI("nativeEditorOnDestroy");
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GameEditorActivity_nativeEditorOnSurfaceChanged(JNIEnv*, jobject, jint width, jint height) {
    if (gEngine != nullptr) {
        gEngine->initialize(width, height);
    }
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GameEditorActivity_nativeEditorOnFrame(JNIEnv*, jobject) {
    if (gEngine != nullptr) {
        gEngine->update();
        gEngine->render();
    }
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GameEditorActivity_nativeEditorSetNodePosition(JNIEnv* env, jobject, jstring nodeName, jfloat x, jfloat y, jfloat z) {
    if (gEngine == nullptr) return;
    
    auto scene = gEngine->getCurrentScene();
    if (!scene) return;
    
    const char* name = env->GetStringUTFChars(nodeName, nullptr);
    auto node = scene->findNodeByName(name);
    if (node) {
        node->getTransform().setPosition(GameEngine::vec3(x, y, z));
    }
    env->ReleaseStringUTFChars(nodeName, name);
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GameEditorActivity_nativeEditorSetNodeRotation(JNIEnv* env, jobject, jstring nodeName, jfloat rx, jfloat ry, jfloat rz) {
    if (gEngine == nullptr) return;
    
    auto scene = gEngine->getCurrentScene();
    if (!scene) return;
    
    const char* name = env->GetStringUTFChars(nodeName, nullptr);
    auto node = scene->findNodeByName(name);
    if (node) {
        node->getTransform().setRotationEuler(GameEngine::vec3(rx, ry, rz));
    }
    env->ReleaseStringUTFChars(nodeName, name);
}

JNIEXPORT void JNICALL
Java_com_example_gameengine_GameEditorActivity_nativeEditorSetNodeScale(JNIEnv* env, jobject, jstring nodeName, jfloat sx, jfloat sy, jfloat sz) {
    if (gEngine == nullptr) return;
    
    auto scene = gEngine->getCurrentScene();
    if (!scene) return;
    
    const char* name = env->GetStringUTFChars(nodeName, nullptr);
    auto node = scene->findNodeByName(name);
    if (node) {
        node->getTransform().setScale(GameEngine::vec3(sx, sy, sz));
    }
    env->ReleaseStringUTFChars(nodeName, name);
}

}
