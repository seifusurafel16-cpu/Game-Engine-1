#pragma once

#include "Math.h"
#include <memory>
#include <string>
#include <vector>
#include <map>

namespace GameEngine {

class Node;
class Scene;
class Shader;
class Renderer3D;
class Renderer2D;

class Graphics {
public:
    Graphics();
    ~Graphics();

    void initialize(int width, int height);
    void shutdown();
    void resize(int width, int height);
    
    void renderFrame(Scene* scene);
    void renderScene(Scene* scene);
    void renderNode(Node* node, Shader* shader);

    int getScreenWidth() const { return screenWidth; }
    int getScreenHeight() const { return screenHeight; }

    std::shared_ptr<Shader> getShader(const std::string& name);
    std::shared_ptr<Shader> createShader(const std::string& name, const std::string& vertSource, const std::string& fragSource);
    
    Renderer3D* getRenderer3D() { return renderer3D.get(); }
    Renderer2D* getRenderer2D() { return renderer2D.get(); }

private:
    int screenWidth = 1024;
    int screenHeight = 576;

    std::unique_ptr<Renderer3D> renderer3D;
    std::unique_ptr<Renderer2D> renderer2D;
    std::map<std::string, std::shared_ptr<Shader>> shaders;

    void setupDefaultShaders();
};

}

