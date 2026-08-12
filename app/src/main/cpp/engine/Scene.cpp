#include "Scene.h"

#include <algorithm>

SimpleActor::SimpleActor(const Vec3& position)
    : GameObject(position) {
}

SimpleActor::~SimpleActor() = default;

void SimpleActor::update(float deltaTime) {
    rotation_ += deltaTime * 35.0f;
    position_.x += deltaTime * 0.15f;
    if (position_.x > 2.0f) {
        position_.x = -2.0f;
    }
}

void SimpleActor::render() {
    (void)rotation_;
}

Scene::Scene() = default;
Scene::~Scene() = default;

void Scene::addGameObject(std::shared_ptr<GameObject> object) {
    if (object) {
        objects_.push_back(object);
    }
}

void Scene::update(float deltaTime) {
    for (auto& object : objects_) {
        if (object) {
            object->update(deltaTime);
        }
    }
}

void Scene::render() {
    for (auto& object : objects_) {
        if (object) {
            object->render();
        }
    }
}

void Scene::clear() {
    objects_.clear();
}
