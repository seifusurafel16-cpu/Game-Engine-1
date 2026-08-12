#pragma once

#include "Camera.h"
#include "Renderer.h"
#include "Shader.h"

class Graphics {
public:
    Graphics();
    ~Graphics();

    void initialize();
    void resize(int width, int height);
    void renderFrame();

    Camera& camera();
    Renderer& renderer();

private:
    Camera camera_;
    Renderer renderer_;
    Shader shader_;
};
