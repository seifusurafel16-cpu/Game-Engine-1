#include "ResourceManager.h"

ResourceManager::ResourceManager() = default;
ResourceManager::~ResourceManager() = default;

Shader* ResourceManager::loadShader(const std::string& name,
                                    const std::string& vertexSource,
                                    const std::string& fragmentSource) {
    auto result = shaders_.emplace(name, Shader());
    if (!result.second) {
        return &result.first->second;
    }
    result.first->second.compileFromSource(vertexSource, fragmentSource);
    return &result.first->second;
}

Shader* ResourceManager::getShader(const std::string& name) {
    auto it = shaders_.find(name);
    if (it == shaders_.end()) {
        return nullptr;
    }
    return &it->second;
}

void ResourceManager::clear() {
    shaders_.clear();
}
