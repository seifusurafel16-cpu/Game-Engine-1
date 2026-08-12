#include "Shader.h"
#include <GLES3/gl3.h>
#include <glm/gtc/type_ptr.hpp>
#include <android/log.h>

namespace GameEngine {

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "GameEngine", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "GameEngine", __VA_ARGS__)

Shader::Shader() : programId(0) {}

Shader::Shader(GLuint programId_) : programId(programId_) {}

Shader::~Shader() {
    destroy();
}

GLuint Shader::compileShader(GLenum type, const std::string& source) {
    const GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    int status = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE) {
        int length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        if (length > 0) {
            std::string buffer(length, ' ');
            glGetShaderInfoLog(shader, length, nullptr, &buffer[0]);
            LOGE("Shader compilation failed: %s", buffer.c_str());
        }
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::compile(const std::string& vertexSource, const std::string& fragmentSource) {
    const GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    const GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    
    if (vertexShader == 0 || fragmentShader == 0) {
        if (vertexShader != 0) glDeleteShader(vertexShader);
        if (fragmentShader != 0) glDeleteShader(fragmentShader);
        return false;
    }

    programId = glCreateProgram();
    glAttachShader(programId, vertexShader);
    glAttachShader(programId, fragmentShader);
    glLinkProgram(programId);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int linkStatus = 0;
    glGetProgramiv(programId, GL_LINK_STATUS, &linkStatus);
    if (linkStatus == GL_FALSE) {
        int length = 0;
        glGetProgramiv(programId, GL_INFO_LOG_LENGTH, &length);
        if (length > 0) {
            std::string buffer(length, ' ');
            glGetProgramInfoLog(programId, length, nullptr, &buffer[0]);
            LOGE("Program linking failed: %s", buffer.c_str());
        }
        glDeleteProgram(programId);
        programId = 0;
        return false;
    }

    return true;
}

void Shader::use() const {
    if (programId != 0) {
        glUseProgram(programId);
    }
}

void Shader::destroy() {
    if (programId != 0) {
        glDeleteProgram(programId);
        programId = 0;
    }
}

GLint Shader::getUniformLocation(const std::string& name) {
    return glGetUniformLocation(programId, name.c_str());
}

void Shader::setMat4(const std::string& name, const mat4& value) {
    GLint loc = getUniformLocation(name);
    if (loc != -1) {
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
    }
}

void Shader::setMat3(const std::string& name, const mat3& value) {
    GLint loc = getUniformLocation(name);
    if (loc != -1) {
        glUniformMatrix3fv(loc, 1, GL_FALSE, glm::value_ptr(value));
    }
}

void Shader::setVec3(const std::string& name, const vec3& value) {
    GLint loc = getUniformLocation(name);
    if (loc != -1) {
        glUniform3f(loc, value.x, value.y, value.z);
    }
}

void Shader::setVec4(const std::string& name, const vec4& value) {
    GLint loc = getUniformLocation(name);
    if (loc != -1) {
        glUniform4f(loc, value.x, value.y, value.z, value.w);
    }
}

void Shader::setVec2(const std::string& name, const vec2& value) {
    GLint loc = getUniformLocation(name);
    if (loc != -1) {
        glUniform2f(loc, value.x, value.y);
    }
}

void Shader::setFloat(const std::string& name, float value) {
    GLint loc = getUniformLocation(name);
    if (loc != -1) {
        glUniform1f(loc, value);
    }
}

void Shader::setInt(const std::string& name, int value) {
    GLint loc = getUniformLocation(name);
    if (loc != -1) {
        glUniform1i(loc, value);
    }
}

}

