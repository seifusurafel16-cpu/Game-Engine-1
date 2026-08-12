#pragma once

#include <cstdint>

#include "Application.h"
#include "Graphics.h"
#include "Input.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "Scene.h"
#include "Time.h"

class Engine {
public:
    Engine();
    ~Engine();

    void initializeRenderer();
    void resize(int width, int height);
    void update();
    void render();
    void resume();
    void pause();

    Renderer& getRenderer();
    Input& getInput();
    Scene& getScene();
    Time& getTime();
    Graphics& getGraphics();
    ResourceManager& getResources();

private:
    Application application_;
    Graphics graphics_;
    Renderer renderer_;
    Input input_;
    Scene scene_;
    Time time_;
    ResourceManager resources_;
    bool initialized_ = false;
};
