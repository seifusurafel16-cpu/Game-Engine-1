#pragma once

#include <memory>
#include <vector>

#include "GameObject.h"

class SimpleActor : public GameObject {
public:
    explicit SimpleActor(const Vec3& position = Vec3(0.0f, 0.0f, 0.0f));
    ~SimpleActor() override;

    void update(float deltaTime) override;
    void render() override;

private:
    float rotation_ = 0.0f;
};

class Scene {
public:
    Scene();
    ~Scene();

    void addGameObject(std::shared_ptr<GameObject> object);
    void update(float deltaTime);
    void render();
    void clear();

private:
    std::vector<std::shared_ptr<GameObject>> objects_;
};
