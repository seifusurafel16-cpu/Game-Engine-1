#pragma once

#include <string>

class Shader {
public:
    Shader();
    ~Shader();

    bool compileFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    void use() const;
    void destroy();

    unsigned int id() const;

private:
    unsigned int programId_ = 0;
};
