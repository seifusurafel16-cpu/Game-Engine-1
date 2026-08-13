#include "AssetManager.h"

namespace GameEngine {

AssetManager::AssetManager() {}
AssetManager::~AssetManager() {}
std::string AssetManager::loadAsset(const std::string& path) { return path; }
void AssetManager::unloadAsset(const std::string& path) {}

}
