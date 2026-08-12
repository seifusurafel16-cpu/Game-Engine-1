#include "AssetManager.h"

#include <fstream>

AssetManager::AssetManager() = default;
AssetManager::~AssetManager() = default;

bool AssetManager::loadTextFile(const std::string& path, std::string& output) {
    auto it = cache_.find(path);
    if (it != cache_.end()) {
        output = it->second;
        return true;
    }

    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    cache_[path] = content;
    output = content;
    return true;
}

void AssetManager::clear() {
    cache_.clear();
}
