#pragma once

#include "GameObject.h"
#include <memory>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>

namespace GameEngine {

class Scene {
public:
    Scene(const std::string& name = "Scene");
    ~Scene() = default;

    const std::string& getName() const { return sceneName; }
    void setName(const std::string& name) { sceneName = name; }

    std::shared_ptr<Node> createNode(const std::string& name, NodeType type = NodeType::Node);
    void removeNode(std::shared_ptr<Node> node);
    void addNode(std::shared_ptr<Node> node);

    std::shared_ptr<Node> getRootNode() { return rootNode; }
    const std::shared_ptr<Node>& getRootNode() const { return rootNode; }

    std::shared_ptr<Camera3D> getMainCamera() const { return mainCamera; }
    void setMainCamera(std::shared_ptr<Camera3D> camera) { mainCamera = camera; }

    std::vector<std::shared_ptr<Light>>& getLights() { return lights; }
    const std::vector<std::shared_ptr<Light>>& getLights() const { return lights; }

    void update(float deltaTime);
    void render();

    void serialize(const std::string& filename) const;
    void deserialize(const std::string& filename);

    std::shared_ptr<Node> findNodeByName(const std::string& name);

private:
    std::string sceneName;
    std::shared_ptr<Node> rootNode;
    std::shared_ptr<Camera3D> mainCamera;
    std::vector<std::shared_ptr<Light>> lights;
};

}

