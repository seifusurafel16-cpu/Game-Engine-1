#include "ResourceManager.h"
#include <GLES3/gl3.h>

namespace GameEngine {

ResourceManager::ResourceManager() {}

ResourceManager::~ResourceManager() {
    unloadAll();
}

GLuint ResourceManager::createPlaceholderTexture() {
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    unsigned char pixels[4 * 4 * 4] = {};
    for (int i = 0; i < 16; i++) {
        pixels[i * 4] = 255;
        pixels[i * 4 + 1] = 255;
        pixels[i * 4 + 2] = 255;
        pixels[i * 4 + 3] = 255;
    }
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 4, 4, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    
    return textureID;
}

GLuint ResourceManager::loadTexture(const std::string& path) {
    return createPlaceholderTexture();
}

GLuint ResourceManager::getTexture(const std::string& path) {
    auto it = textures.find(path);
    if (it != textures.end()) {
        return it->second;
    }
    return 0;
}

void ResourceManager::unloadTexture(const std::string& path) {
    auto it = textures.find(path);
    if (it != textures.end()) {
        glDeleteTextures(1, &it->second);
        textures.erase(it);
    }
}

void ResourceManager::unloadAll() {
    for (auto& pair : textures) {
        glDeleteTextures(1, &pair.second);
    }
    textures.clear();
}

}
