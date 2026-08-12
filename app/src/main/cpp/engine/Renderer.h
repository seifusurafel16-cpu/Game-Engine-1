#pragma once

#include <cstdint>

#include <GLES3/gl3.h>

class Renderer {
public:
    Renderer();
    ~Renderer();

    void initialize();
    void resize(int width, int height);
    void renderFrame();
    void shutdown();

    int width() const;
    int height() const;
    bool initialized() const;

private:
    GLuint createShader(GLenum type, const char* source) const;
    GLuint createProgram(const char* vertexSource, const char* fragmentSource) const;

    int width_ = 0;
    int height_ = 0;
    bool initialized_ = false;
    float clearColor_[4] = {0.08f, 0.10f, 0.16f, 1.0f};

    GLuint program_ = 0;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
};
