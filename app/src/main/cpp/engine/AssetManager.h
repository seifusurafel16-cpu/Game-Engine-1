#pragma once

#include <string>
#include <memory>

namespace GameEngine {

class AssetManager {
public:
    AssetManager();
    ~AssetManager();
    
    std::string loadAsset(const std::string& path);
    void unloadAsset(const std::string& path);
};

}
