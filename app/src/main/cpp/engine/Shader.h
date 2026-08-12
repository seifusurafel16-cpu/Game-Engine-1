#pragma once

#include "Math.h"
#include <GLES3/gl3.h>
#include <string>

namespace GameEngine {

class Shader {
public:
    Shader();
    explicit Shader(GLuint programId);
    ~Shader();

    bool compile(const std::string& vertexSource, const std::string& fragmentSource);
    void use() const;
    void destroy();

    GLuint getId() const { return programId; }

    // Uniform setters
    void setMat4(const std::string& name, const mat4& value);
    void setMat3(const std::string& name, const mat3& value);
    void setVec3(const std::string& name, const vec3& value);
    void setVec4(const std::string& name, const vec4& value);
    void setVec2(const std::string& name, const vec2& value);
    void setFloat(const std::string& name, float value);
    void setInt(const std::string& name, int value);

private:
    GLuint programId = 0;

    GLint getUniformLocation(const std::string& name);
    GLuint compileShader(GLenum type, const std::string& source);
};

}

