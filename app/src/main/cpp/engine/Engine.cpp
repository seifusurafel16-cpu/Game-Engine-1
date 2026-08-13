#include "Engine.h"
#include <android/log.h>
#include <fstream>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "GameEngine", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "GameEngine", __VA_ARGS__)

namespace GameEngine {

Engine::Engine() : graphics(nullptr), currentScene(nullptr), running(true) {}

Engine::~Engine() {
    shutdown();
}

void Engine::initialize(int width, int height) {
    screenWidth = width;
    screenHeight = height;

    graphics = std::make_unique<Graphics>();
    graphics->initialize(width, height);

    LOGI("Engine initialized with resolution %dx%d", width, height);
}

void Engine::shutdown() {
    if (graphics) {
        graphics->shutdown();
    }
    LOGI("Engine shut down");
}

void Engine::resize(int width, int height) {
    screenWidth = width;
    screenHeight = height;
    if (graphics) {
        graphics->resize(width, height);
    }
}

void Engine::update() {
    time.update();
    
    if (currentScene) {
        currentScene->update(time.getDeltaTime());
    }
}

void Engine::render() {
    if (!graphics || !currentScene) return;
    
    graphics->renderFrame(currentScene.get());
}

void Engine::createDefaultScene() {
    currentScene = std::make_shared<Scene>("MainScene");
    
    // Create main camera
    auto camera = currentScene->createNode("Camera3D", NodeType::Camera3D);
    auto camera3D = std::dynamic_pointer_cast<Camera3D>(camera);
    if (camera3D) {
        camera3D->getTransform().setPosition(vec3(0.0f, 5.0f, 10.0f));
        camera3D->getTransform().setRotationEuler(vec3(-0.3f, 0.0f, 0.0f));
        currentScene->setMainCamera(camera3D);
        currentScene->addNode(camera);
    }
    
    // Create directional light
    auto light = currentScene->createNode("DirectionalLight", NodeType::Light);
    auto lightNode = std::dynamic_pointer_cast<Light>(light);
    if (lightNode) {
        lightNode->setLightType(Light::LightType::Directional);
        lightNode->setColor(vec3(1.0f, 1.0f, 1.0f));
        lightNode->setIntensity(1.0f);
        lightNode->getTransform().setRotationEuler(vec3(Math::toRadians(-45.0f), Math::toRadians(-45.0f), 0.0f));
        currentScene->addNode(light);
    }
    
    // Create Cube
    auto cube = currentScene->createNode("Cube", NodeType::Mesh);
    auto cubeMesh = std::dynamic_pointer_cast<Mesh>(cube);
    if (cubeMesh) {
        cubeMesh->getTransform().setPosition(vec3(0.0f, 1.0f, 0.0f));
        cubeMesh->getTransform().setScale(vec3(1.0f, 1.0f, 1.0f));
        currentScene->addNode(cube);
    }
    
    // Create Ground
    auto ground = currentScene->createNode("Ground", NodeType::Mesh);
    auto groundMesh = std::dynamic_pointer_cast<Mesh>(ground);
    if (groundMesh) {
        groundMesh->getTransform().setPosition(vec3(0.0f, 0.0f, 0.0f));
        groundMesh->getTransform().setScale(vec3(20.0f, 0.1f, 20.0f));
        currentScene->addNode(ground);
    }

    LOGI("Default scene created");
}

void Engine::loadSceneFromFile(const std::string& filename) {
    if (!currentScene) {
        currentScene = std::make_shared<Scene>("LoadedScene");
    }
    currentScene->deserialize(filename);
    LOGI("Scene loaded from %s", filename.c_str());
}

void Engine::saveSceneToFile(const std::string& filename) {
    if (currentScene) {
        currentScene->serialize(filename);
        LOGI("Scene saved to %s", filename.c_str());
    }
}

}
