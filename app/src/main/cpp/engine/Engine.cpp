#include "Engine.h"

#include <android/log.h>
#include <memory>

namespace {
    constexpr const char* kTag = "GameEngine";
}

Engine::Engine() : application_(), graphics_(), renderer_(), input_(), scene_(), time_(), resources_() {
    application_.initialize();
    graphics_.initialize();
    auto actor = std::make_shared<SimpleActor>(Vec3(0.0f, 0.0f, 0.0f));
    scene_.addGameObject(actor);
    __android_log_print(ANDROID_LOG_INFO, kTag, "Engine initialized");
}

Engine::~Engine() {
    application_.shutdown();
    renderer_.shutdown();
    __android_log_print(ANDROID_LOG_INFO, kTag, "Engine destroyed");
}

void Engine::initializeRenderer() {
    graphics_.initialize();
    renderer_.initialize();
    initialized_ = true;
}

void Engine::resize(int width, int height) {
    application_.setWindowSize(width, height);
    graphics_.resize(width, height);
    renderer_.resize(width, height);
}

void Engine::update() {
    time_.update();
    scene_.update(time_.deltaTime());
    graphics_.camera().update();
}

void Engine::render() {
    if (!initialized_) {
        initializeRenderer();
    }
    graphics_.renderFrame();
    scene_.render();
}

void Engine::resume() {
    time_.reset();
    __android_log_print(ANDROID_LOG_INFO, kTag, "Engine resumed");
}

void Engine::pause() {
    __android_log_print(ANDROID_LOG_INFO, kTag, "Engine paused");
}

Renderer& Engine::getRenderer() {
    return renderer_;
}

Input& Engine::getInput() {
    return input_;
}

Scene& Engine::getScene() {
    return scene_;
}

Time& Engine::getTime() {
    return time_;
}

Graphics& Engine::getGraphics() {
    return graphics_;
}

ResourceManager& Engine::getResources() {
    return resources_;
}
