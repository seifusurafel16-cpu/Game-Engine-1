#pragma once

#include <string>
#include <map>
#include <memory>
#include <GLES3/gl3.h>

namespace GameEngine {

class ResourceManager {
public:
    ResourceManager();
    ~ResourceManager();

    GLuint loadTexture(const std::string& path);
    GLuint getTexture(const std::string& path);
    void unloadTexture(const std::string& path);
    void unloadAll();

private:
    std::map<std::string, GLuint> textures;
    GLuint createPlaceholderTexture();
};

}
