#pragma once

#include "Graphics.h"
#include "Input.h"
#include "Scene.h"
#include "Time.h"
#include <memory>
#include <string>

namespace GameEngine {

class Engine {
public:
    Engine();
    ~Engine();

    void initialize(int width, int height);
    void shutdown();
    void resize(int width, int height);
    void update();
    void render();

    Graphics* getGraphics() { return graphics.get(); }
    InputManager& getInputManager() { return InputManager::getInstance(); }
    Scene* getCurrentScene() { return currentScene.get(); }
    
    void setCurrentScene(std::shared_ptr<Scene> scene) { currentScene = scene; }
    void createDefaultScene();
    
    void loadSceneFromFile(const std::string& filename);
    void saveSceneToFile(const std::string& filename);

    bool isRunning() const { return running; }
    void setRunning(bool run) { running = run; }

    float getDeltaTime() const { return time.getDeltaTime(); }
    float getTotalTime() const { return time.getTotalTime(); }

private:
    std::unique_ptr<Graphics> graphics;
    std::shared_ptr<Scene> currentScene;
    Time time;
    bool running = true;
    int screenWidth = 1024;
    int screenHeight = 576;
};

}

