#include "GameObject.h"
#include "Graphics.h"
#include <glm/gtc/matrix_transform.hpp>
#include <nlohmann/json.hpp>
#include <algorithm>

namespace GameEngine {

// ==================== Node ====================
Node::Node(const std::string& name) 
    : name(name), parent(nullptr), active(true), nodeType(NodeType::Node) {}

Node::~Node() = default;

void Node::update(float deltaTime) {}

void Node::render() {}

void Node::serialize(nlohmann::json& json) const {
    json["name"] = name;
    json["nodeType"] = static_cast<int>(nodeType);
    json["active"] = active;
    
    // Serialize transform
    auto pos = transform.getPosition();
    auto rot = transform.getRotationEuler();
    auto scl = transform.getScale();
    
    json["position"] = {pos.x, pos.y, pos.z};
    json["rotation"] = {rot.x, rot.y, rot.z};
    json["scale"] = {scl.x, scl.y, scl.z};
    
    // Serialize children
    json["children"] = nlohmann::json::array();
    for (const auto& child : children) {
        nlohmann::json childJson;
        child->serialize(childJson);
        json["children"].push_back(childJson);
    }
}

void Node::deserialize(const nlohmann::json& json) {
    if (json.contains("name")) name = json["name"];
    if (json.contains("active")) active = json["active"];
    
    if (json.contains("position")) {
        auto pos = json["position"];
        transform.setPosition(vec3(pos[0], pos[1], pos[2]));
    }
    if (json.contains("rotation")) {
        auto rot = json["rotation"];
        transform.setRotationEuler(vec3(rot[0], rot[1], rot[2]));
    }
    if (json.contains("scale")) {
        auto scl = json["scale"];
        transform.setScale(vec3(scl[0], scl[1], scl[2]));
    }
}

void Node::addChild(std::shared_ptr<Node> child) {
    if (!child) return;
    auto it = std::find(children.begin(), children.end(), child);
    if (it == children.end()) {
        children.push_back(child);
        child->setParent(this);
        child->transform.setParent(&transform);
    }
}

void Node::removeChild(std::shared_ptr<Node> child) {
    auto it = std::find(children.begin(), children.end(), child);
    if (it != children.end()) {
        children.erase(it);
        child->setParent(nullptr);
        child->transform.setParent(nullptr);
    }
}

void Node::setParent(Node* newParent) {
    parent = newParent;
}

void Node::recursiveUpdate(float deltaTime) {
    if (!active) return;
    
    update(deltaTime);
    for (auto& child : children) {
        child->recursiveUpdate(deltaTime);
    }
}

void Node::recursiveRender() {
    if (!active) return;
    
    render();
    for (auto& child : children) {
        child->recursiveRender();
    }
}

std::shared_ptr<Node> Node::findChildByName(const std::string& childName) {
    for (auto& child : children) {
        if (child->getName() == childName) {
            return child;
        }
        auto found = child->findChildByName(childName);
        if (found) return found;
    }
    return nullptr;
}

// ==================== Node2D ====================
Node2D::Node2D(const std::string& name) : Node(name) {
    nodeType = NodeType::Node2D;
}

void Node2D::render() {
    Node::render();
}

// ==================== Node3D ====================
Node3D::Node3D(const std::string& name) : Node(name) {
    nodeType = NodeType::Node3D;
}

void Node3D::render() {
    Node::render();
}

// ==================== Sprite2D ====================
Sprite2D::Sprite2D(const std::string& name) : Node2D(name), textureId(0) {
    nodeType = NodeType::Sprite2D;
}

void Sprite2D::render() {
    Node2D::render();
    // Sprite rendering will be handled by the 2D renderer
}

// ==================== Mesh ====================
Mesh::Mesh(const std::string& name) 
    : Node3D(name), vao(0), vbo(0), ebo(0), indexCount(0) {
    nodeType = NodeType::Mesh;
}

void Mesh::render() {
    Node3D::render();
    // Mesh rendering will be handled by the 3D renderer
}

void Mesh::setMeshData(const std::string& path) {
    meshPath = path;
}

void Mesh::setMaterial(const std::string& materialName_) {
    materialName = materialName_;
}

// ==================== Light ====================
Light::Light(const std::string& name, LightType type) 
    : Node3D(name), lightType(type), color(1.0f), intensity(1.0f) {
    nodeType = NodeType::Light;
}

// ==================== Camera2D ====================
Camera2D::Camera2D(const std::string& name) 
    : Node2D(name), width(1024.0f), height(576.0f), zoom(1.0f) {
    nodeType = NodeType::Camera2D;
}

void Camera2D::setSize(float w, float h) {
    width = w;
    height = h;
}

mat4 Camera2D::getViewMatrix() const {
    vec3 pos = transform.getWorldPosition();
    return glm::lookAt(pos, pos + vec3(0.0f, 0.0f, 1.0f), vec3(0.0f, 1.0f, 0.0f));
}

mat4 Camera2D::getProjectionMatrix(float screenWidth, float screenHeight) const {
    float aspect = screenWidth / screenHeight;
    float h = height / (2.0f * zoom);
    float w = h * aspect;
    return glm::ortho(-w, w, -h, h, -1.0f, 1000.0f);
}

// ==================== Camera3D ====================
Camera3D::Camera3D(const std::string& name) 
    : Node3D(name), fov(45.0f), nearPlane(0.1f), farPlane(1000.0f) {
    nodeType = NodeType::Camera3D;
}

mat4 Camera3D::getViewMatrix() const {
    vec3 pos = transform.getWorldPosition();
    vec3 forward = transform.getForward();
    vec3 up = transform.getUp();
    return glm::lookAt(pos, pos + forward, up);
}

mat4 Camera3D::getProjectionMatrix(float screenWidth, float screenHeight) const {
    float aspect = screenWidth / screenHeight;
    return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
}

}
