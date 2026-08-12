#include "Shader.h"

#include <GLES3/gl3.h>

namespace {
static unsigned int compileShader(GLenum type, const std::string& source) {
    const unsigned int shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    int status = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE) {
        int length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        if (length > 0) {
            char buffer[512];
            glGetShaderInfoLog(shader, length, nullptr, buffer);
            (void)buffer;
        }
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}
}

Shader::Shader() = default;
Shader::~Shader() = default;

bool Shader::compileFromSource(const std::string& vertexSource, const std::string& fragmentSource) {
    const unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    const unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (vertexShader == 0 || fragmentShader == 0) {
        if (vertexShader != 0) glDeleteShader(vertexShader);
        if (fragmentShader != 0) glDeleteShader(fragmentShader);
        return false;
    }

    programId_ = glCreateProgram();
    glAttachShader(programId_, vertexShader);
    glAttachShader(programId_, fragmentShader);
    glLinkProgram(programId_);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int linkStatus = 0;
    glGetProgramiv(programId_, GL_LINK_STATUS, &linkStatus);
    if (linkStatus == GL_FALSE) {
        glDeleteProgram(programId_);
        programId_ = 0;
        return false;
    }

    return true;
}

void Shader::use() const {
    if (programId_ != 0) {
        glUseProgram(programId_);
    }
}

void Shader::destroy() {
    if (programId_ != 0) {
        glDeleteProgram(programId_);
        programId_ = 0;
    }
}

unsigned int Shader::id() const {
    return programId_;
}
