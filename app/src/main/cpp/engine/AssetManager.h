#pragma once

#include <string>
#include <unordered_map>

class AssetManager {
public:
    AssetManager();
    ~AssetManager();

    bool loadTextFile(const std::string& path, std::string& output);
    void clear();

private:
    std::unordered_map<std::string, std::string> cache_;
};
