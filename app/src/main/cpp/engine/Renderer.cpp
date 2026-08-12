#include "Renderer.h"

#include <cmath>
#include <cstddef>

namespace {
constexpr const char* kVertexShader = R"(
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

constexpr const char* kFragmentShader = R"(
    #version 300 es
    precision highp float;
    in vec3 vColor;
    out vec4 fragColor;
    void main() {
        fragColor = vec4(vColor, 1.0);
    }
)";

constexpr GLfloat kTriangleVertices[] = {
    -0.8f, -0.6f, 1.0f, 0.0f, 0.0f,
     0.8f, -0.6f, 0.0f, 1.0f, 0.0f,
     0.0f,  0.8f, 0.0f, 0.0f, 1.0f
};
}

Renderer::Renderer() = default;
Renderer::~Renderer() = default;

GLuint Renderer::createShader(GLenum type, const char* source) const {
    const GLuint shader = glCreateShader(type);
    if (shader == 0) {
        return 0;
    }

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint status = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE) {
        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0) {
            char* log = new char[static_cast<size_t>(logLength)];
            glGetShaderInfoLog(shader, logLength, nullptr, log);
            (void)log;
            delete[] log;
        }
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint Renderer::createProgram(const char* vertexSource, const char* fragmentSource) const {
    const GLuint vertexShader = createShader(GL_VERTEX_SHADER, vertexSource);
    const GLuint fragmentShader = createShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (vertexShader == 0 || fragmentShader == 0) {
        if (vertexShader != 0) glDeleteShader(vertexShader);
        if (fragmentShader != 0) glDeleteShader(fragmentShader);
        return 0;
    }

    const GLuint program = glCreateProgram();
    if (program == 0) {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return 0;
    }

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (linked == GL_FALSE) {
        GLint logLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0) {
            char* log = new char[static_cast<size_t>(logLength)];
            glGetProgramInfoLog(program, logLength, nullptr, log);
            (void)log;
            delete[] log;
        }
        glDeleteProgram(program);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return program;
}

void Renderer::initialize() {
    if (initialized_) {
        return;
    }

    glClearColor(clearColor_[0], clearColor_[1], clearColor_[2], clearColor_[3]);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    program_ = createProgram(kVertexShader, kFragmentShader);
    if (program_ == 0) {
        initialized_ = false;
        return;
    }

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kTriangleVertices), kTriangleVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), reinterpret_cast<void*>(2 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    initialized_ = true;
}

void Renderer::resize(int width, int height) {
    width_ = width > 0 ? width : 1;
    height_ = height > 0 ? height : 1;
    glViewport(0, 0, width_, height_);
}

void Renderer::renderFrame() {
    if (!initialized_) {
        initialize();
    }

    static float phase = 0.0f;
    phase += 0.02f;
    const float hue = (std::sin(phase) * 0.5f + 0.5f);
    const float r = 0.06f + hue * 0.16f;
    const float g = 0.10f + hue * 0.18f;
    const float b = 0.14f + hue * 0.20f;
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (program_ == 0) {
        return;
    }

    glUseProgram(program_);
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glUseProgram(0);
}

void Renderer::shutdown() {
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    if (program_ != 0) {
        glDeleteProgram(program_);
        program_ = 0;
    }
    initialized_ = false;
}

int Renderer::width() const {
    return width_;
}

int Renderer::height() const {
    return height_;
}

bool Renderer::initialized() const {
    return initialized_;
}
