#pragma once

#include <map>
#include <string>

#include "Shader.h"

class ResourceManager {
public:
    ResourceManager();
    ~ResourceManager();

    Shader* loadShader(const std::string& name,
                       const std::string& vertexSource,
                       const std::string& fragmentSource);
    Shader* getShader(const std::string& name);
    void clear();

private:
    std::map<std::string, Shader> shaders_;
};
