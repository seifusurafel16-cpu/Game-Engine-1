#include "Scene.h"
#include <algorithm>
#include <fstream>

namespace GameEngine {

Scene::Scene(const std::string& name) 
    : sceneName(name) {
    rootNode = std::make_shared<Node>("Root");
}

std::shared_ptr<Node> Scene::createNode(const std::string& name, NodeType type) {
    std::shared_ptr<Node> node;
    
    switch (type) {
        case NodeType::Node2D:
            node = std::make_shared<Node2D>(name);
            break;
        case NodeType::Node3D:
            node = std::make_shared<Node3D>(name);
            break;
        case NodeType::Sprite2D:
            node = std::make_shared<Sprite2D>(name);
            break;
        case NodeType::Mesh:
            node = std::make_shared<Mesh>(name);
            break;
        case NodeType::Camera2D:
            node = std::make_shared<Camera2D>(name);
            break;
        case NodeType::Camera3D: {
            auto camera = std::make_shared<Camera3D>(name);
            node = camera;
            if (!mainCamera) {
                mainCamera = camera;
            }
            break;
        }
        case NodeType::Light: {
            auto light = std::make_shared<Light>(name);
            node = light;
            lights.push_back(light);
            break;
        }
        default:
            node = std::make_shared<Node>(name);
            break;
    }
    
    return node;
}

void Scene::removeNode(std::shared_ptr<Node> node) {
    // Recursively remove from hierarchy
    if (!node) return;
    
    // Remove from lights if it's a light
    auto lightIt = std::find_if(lights.begin(), lights.end(),
        [node](const std::shared_ptr<Light>& light) { return light.get() == node.get(); });
    if (lightIt != lights.end()) {
        lights.erase(lightIt);
    }
}

void Scene::addNode(std::shared_ptr<Node> node) {
    if (!node || !rootNode) return;
    rootNode->addChild(node);
}

void Scene::update(float deltaTime) {
    if (rootNode) {
        rootNode->recursiveUpdate(deltaTime);
    }
}

void Scene::render() {
    if (rootNode) {
        rootNode->recursiveRender();
    }
}

void Scene::serialize(const std::string& filename) const {
    nlohmann::json json;
    json["sceneName"] = sceneName;
    
    if (rootNode) {
        nlohmann::json rootJson;
        rootNode->serialize(rootJson);
        json["root"] = rootJson;
    }
    
    std::ofstream file(filename);
    file << json.dump(2);
    file.close();
}

void Scene::deserialize(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;
    
    nlohmann::json json;
    file >> json;
    file.close();
    
    if (json.contains("sceneName")) {
        sceneName = json["sceneName"];
    }
    
    // Deserialize root and its children
    if (json.contains("root") && rootNode) {
        rootNode->deserialize(json["root"]);
    }
}

std::shared_ptr<Node> Scene::findNodeByName(const std::string& name) {
    if (!rootNode) return nullptr;
    
    if (rootNode->getName() == name) {
        return rootNode;
    }
    return rootNode->findChildByName(name);
}

}

