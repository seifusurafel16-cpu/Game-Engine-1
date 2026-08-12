#include "Sprite.h"

namespace GameEngine {

SpriteComponent::SpriteComponent() {}
SpriteComponent::~SpriteComponent() {}
void SpriteComponent::setTexture(unsigned int texId) { textureId = texId; }
unsigned int SpriteComponent::getTexture() const { return textureId; }

}
