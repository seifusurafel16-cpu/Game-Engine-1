#pragma once

#include "Transform.h"
#include <vector>
#include <memory>
#include <string>
#include <unordered_map>

namespace GameEngine {

enum class NodeType {
    Node,
    Node2D,
    Node3D,
    Sprite2D,
    Mesh,
    Camera2D,
    Camera3D,
    Light,
    ParticleSystem,
    AudioSource
};

class Node {
public:
    explicit Node(const std::string& name = "Node");
    virtual ~Node();

    virtual void update(float deltaTime);
    virtual void render();
    virtual void serialize(class nlohmann::json& json) const;
    virtual void deserialize(const class nlohmann::json& json);

    const std::string& getName() const { return name; }
    void setName(const std::string& newName) { name = newName; }

    Transform& getTransform() { return transform; }
    const Transform& getTransform() const { return transform; }

    void addChild(std::shared_ptr<Node> child);
    void removeChild(std::shared_ptr<Node> child);
    const std::vector<std::shared_ptr<Node>>& getChildren() const { return children; }

    Node* getParent() const { return parent; }
    void setParent(Node* newParent);

    void setActive(bool active_) { active = active_; }
    bool isActive() const { return active; }

    void setNodeType(NodeType type) { nodeType = type; }
    NodeType getNodeType() const { return nodeType; }

    void recursiveUpdate(float deltaTime);
    void recursiveRender();

    std::shared_ptr<Node> findChildByName(const std::string& childName);

    template<typename T>
    std::shared_ptr<T> getComponent() {
        auto it = components.find(typeid(T).name());
        if (it != components.end()) {
            return std::static_pointer_cast<T>(it->second);
        }
        return nullptr;
    }

    template<typename T, typename... Args>
    std::shared_ptr<T> addComponent(Args&&... args) {
        auto component = std::make_shared<T>(std::forward<Args>(args)...);
        components[typeid(T).name()] = component;
        return component;
    }

protected:
    std::string name;
    Transform transform;
    Node* parent = nullptr;
    std::vector<std::shared_ptr<Node>> children;
    std::unordered_map<std::string, std::shared_ptr<void>> components;
    bool active = true;
    NodeType nodeType = NodeType::Node;
};

class Node2D : public Node {
public:
    explicit Node2D(const std::string& name = "Node2D");
    void render() override;
};

class Node3D : public Node {
public:
    explicit Node3D(const std::string& name = "Node3D");
    void render() override;
};

class Sprite2D : public Node2D {
public:
    explicit Sprite2D(const std::string& name = "Sprite2D");
    void render() override;
    void setTextureId(unsigned int texId) { textureId = texId; }
    unsigned int getTextureId() const { return textureId; }

private:
    unsigned int textureId = 0;
};

class Mesh : public Node3D {
public:
    explicit Mesh(const std::string& name = "Mesh");
    void render() override;
    void setMeshData(const std::string& meshPath);
    void setMaterial(const std::string& materialName);

private:
    std::string meshPath;
    std::string materialName;
    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int ebo = 0;
    unsigned int indexCount = 0;
};

class Light : public Node3D {
public:
    enum class LightType {
        Directional,
        Point,
        Spot
    };

    explicit Light(const std::string& name = "Light", LightType type = LightType::Directional);
    
    void setLightType(LightType type) { lightType = type; }
    LightType getLightType() const { return lightType; }
    
    void setColor(const vec3& color_) { color = color_; }
    vec3 getColor() const { return color; }
    
    void setIntensity(float intensity_) { intensity = intensity_; }
    float getIntensity() const { return intensity; }

private:
    LightType lightType;
    vec3 color = vec3(1.0f);
    float intensity = 1.0f;
};

class Camera2D : public Node2D {
public:
    explicit Camera2D(const std::string& name = "Camera2D");
    
    void setSize(float width, float height);
    void setZoom(float zoom_) { zoom = zoom_; }
    float getZoom() const { return zoom; }
    
    mat4 getViewMatrix() const;
    mat4 getProjectionMatrix(float screenWidth, float screenHeight) const;

private:
    float width = 1024.0f;
    float height = 576.0f;
    float zoom = 1.0f;
};

class Camera3D : public Node3D {
public:
    explicit Camera3D(const std::string& name = "Camera3D");
    
    void setFOV(float fov_) { fov = fov_; }
    float getFOV() const { return fov; }
    
    void setNearPlane(float near_) { nearPlane = near_; }
    void setFarPlane(float far_) { farPlane = far_; }
    
    mat4 getViewMatrix() const;
    mat4 getProjectionMatrix(float screenWidth, float screenHeight) const;

private:
    float fov = 45.0f;
    float nearPlane = 0.1f;
    float farPlane = 1000.0f;
};

}

