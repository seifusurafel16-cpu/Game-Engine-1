#pragma once

#include "GameObject.h"

namespace GameEngine {

class SpriteComponent {
public:
    SpriteComponent();
    ~SpriteComponent();
    
    void setTexture(unsigned int textureId);
    unsigned int getTexture() const;

private:
    unsigned int textureId = 0;
};

}
