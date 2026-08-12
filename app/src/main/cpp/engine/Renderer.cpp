#include "Renderer.h"
#include "Shader.h"
#include "GameObject.h"
#include <GLES3/gl3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>

namespace GameEngine {

// ==================== BaseRenderer ====================
void BaseRenderer::setClearColor(const vec4& color) {
    clearColor = color;
    glClearColor(color.r, color.g, color.b, color.a);
}

GLuint BaseRenderer::createVAO(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    return VAO;
}

void BaseRenderer::deleteVAO(GLuint vao) {
    glDeleteVertexArrays(1, &vao);
}

// ==================== Renderer3D ====================
Renderer3D::Renderer3D() : cubeVAO(0), gridVAO(0) {}

Renderer3D::~Renderer3D() {
    shutdown();
}

void Renderer3D::initialize() {
    createCube();
    createGrid(20);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    setClearColor(vec4(0.08f, 0.10f, 0.16f, 1.0f));
}

void Renderer3D::shutdown() {
    if (cubeVAO != 0) {
        deleteVAO(cubeVAO);
        cubeVAO = 0;
    }
    if (gridVAO != 0) {
        deleteVAO(gridVAO);
        gridVAO = 0;
    }
}

void Renderer3D::beginFrame() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer3D::endFrame() {
}

void Renderer3D::createCube() {
    std::vector<Vertex> vertices = {
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
        {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}}
    };

    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,
        4, 6, 5, 4, 7, 6,
        8, 9, 10, 10, 11, 8,
        12, 14, 13, 12, 15, 14,
        16, 18, 17, 18, 19, 17,
        20, 21, 22, 22, 23, 20
    };

    cubeVAO = createVAO(vertices, indices);
    cubeIndexCount = indices.size();
}

void Renderer3D::createGrid(int size) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (int x = -size / 2; x <= size / 2; x++) {
        for (int z = -size / 2; z <= size / 2; z++) {
            vertices.push_back({{float(x), 0.0f, float(z)}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}});
        }
    }

    int gridSize = size + 1;
    for (int x = 0; x < size; x++) {
        for (int z = 0; z < size; z++) {
            int a = x * gridSize + z;
            int b = a + 1;
            int c = a + gridSize;
            int d = c + 1;
            
            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(c);
            indices.push_back(b);
            indices.push_back(d);
            indices.push_back(c);
        }
    }

    gridVAO = createVAO(vertices, indices);
    gridIndexCount = indices.size();
}

void Renderer3D::renderMesh(const mat4& transform, unsigned int vao, unsigned int indexCount, std::shared_ptr<Shader> shader) {
    if (!shader) return;
    
    shader->use();
    shader->setMat4("uModel", transform);
    
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Renderer3D::renderCube(const mat4& transform, std::shared_ptr<Shader> shader) {
    renderMesh(transform, cubeVAO, cubeIndexCount, shader);
}

void Renderer3D::renderGrid(int size, std::shared_ptr<Shader> shader) {
    mat4 transform = glm::mat4(1.0f);
    renderMesh(transform, gridVAO, gridIndexCount, shader);
}

void Renderer3D::setLights(const std::vector<std::shared_ptr<Light>>& lights) {
    // Lights will be handled in shader
}

// ==================== Renderer2D ====================
Renderer2D::Renderer2D() : quadVAO(0) {}

Renderer2D::~Renderer2D() {
    shutdown();
}

void Renderer2D::initialize() {
    createQuad();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    setClearColor(vec4(0.08f, 0.10f, 0.16f, 1.0f));
}

void Renderer2D::shutdown() {
    if (quadVAO != 0) {
        deleteVAO(quadVAO);
        quadVAO = 0;
    }
}

void Renderer2D::beginFrame() {
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer2D::endFrame() {
}

void Renderer2D::createQuad() {
    std::vector<Vertex> vertices = {
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}}
    };

    std::vector<unsigned int> indices = {0, 1, 2, 2, 3, 0};
    quadVAO = createVAO(vertices, indices);
}

void Renderer2D::renderSprite(const mat4& transform, unsigned int textureId, std::shared_ptr<Shader> shader) {
    if (!shader) return;
    
    shader->use();
    shader->setMat4("uModel", transform);
    shader->setInt("uTexture", 0);
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    glBindVertexArray(quadVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Renderer2D::renderQuad(const mat4& transform, const vec3& color, std::shared_ptr<Shader> shader) {
    if (!shader) return;
    
    shader->use();
    shader->setMat4("uModel", transform);
    shader->setVec3("uColor", color);
    
    glBindVertexArray(quadVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

}
