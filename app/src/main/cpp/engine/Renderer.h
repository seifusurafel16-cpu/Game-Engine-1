#pragma once

#include "Math.h"
#include <GLES3/gl3.h>
#include <memory>
#include <string>
#include <vector>

namespace GameEngine {

class Shader;
class Mesh;
class Light;

struct Vertex {
    vec3 position;
    vec3 normal;
    vec2 texCoord;
};

class BaseRenderer {
public:
    virtual ~BaseRenderer() = default;

    virtual void initialize() = 0;
    virtual void shutdown() = 0;
    virtual void beginFrame() = 0;
    virtual void endFrame() = 0;

    void setClearColor(const vec4& color);

protected:
    vec4 clearColor = vec4(0.08f, 0.10f, 0.16f, 1.0f);

    GLuint createVAO(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    void deleteVAO(GLuint vao);
};

class Renderer3D : public BaseRenderer {
public:
    Renderer3D();
    ~Renderer3D();

    void initialize() override;
    void shutdown() override;
    void beginFrame() override;
    void endFrame() override;

    void renderMesh(const mat4& transform, unsigned int vao, unsigned int indexCount, std::shared_ptr<Shader> shader);
    void renderCube(const mat4& transform, std::shared_ptr<Shader> shader);
    void renderGrid(int size, std::shared_ptr<Shader> shader);
    
    void setLights(const std::vector<std::shared_ptr<Light>>& lights);

private:
    unsigned int cubeVAO = 0;
    unsigned int cubeIndexCount = 0;
    unsigned int gridVAO = 0;
    unsigned int gridIndexCount = 0;

    void createCube();
    void createGrid(int size);
};

class Renderer2D : public BaseRenderer {
public:
    Renderer2D();
    ~Renderer2D();

    void initialize() override;
    void shutdown() override;
    void beginFrame() override;
    void endFrame() override;

    void renderSprite(const mat4& transform, unsigned int textureId, std::shared_ptr<Shader> shader);
    void renderQuad(const mat4& transform, const vec3& color, std::shared_ptr<Shader> shader);

private:
    unsigned int quadVAO = 0;

    void createQuad();
};

}

