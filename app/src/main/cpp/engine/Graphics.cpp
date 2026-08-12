#include "Graphics.h"

#include <string>

namespace {
constexpr const char* kVertex = R"(
    #version 300 es
    precision highp float;
    layout(location = 0) in vec2 aPosition;
    layout(location = 1) in vec3 aColor;
    out vec3 vColor;
    void main() {
        gl_Position = vec4(aPosition, 0.0, 1.0);
        vColor = aColor;
    }
)";

constexpr const char* kFragment = R"(
    #version 300 es
    precision highp float;
    in vec3 vColor;
    out vec4 fragColor;
    void main() {
        fragColor = vec4(vColor, 1.0);
    }
)";
}

Graphics::Graphics() = default;
Graphics::~Graphics() = default;

void Graphics::initialize() {
    shader_.compileFromSource(kVertex, kFragment);
    renderer_.initialize();
    camera_.resize(1280, 720);
}

void Graphics::resize(int width, int height) {
    renderer_.resize(width, height);
    camera_.resize(width, height);
    camera_.update();
}

void Graphics::renderFrame() {
    renderer_.renderFrame();
}

Camera& Graphics::camera() { return camera_; }
Renderer& Graphics::renderer() { return renderer_; }
