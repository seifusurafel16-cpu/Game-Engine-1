#include "Graphics.h"
#include "Renderer.h"
#include "Shader.h"
#include "GameObject.h"
#include "Scene.h"
#include <GLES3/gl3.h>
#include <glm/gtc/matrix_transform.hpp>

namespace GameEngine {

const char* BASIC_VS = R"(
#version 300 es
precision mediump float;
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vNormal;
out vec3 vPosition;
out vec2 vTexCoord;

void main() {
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);
    vPosition = vec3(uModel * vec4(aPosition, 1.0));
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    vTexCoord = aTexCoord;
}
)";

const char* BASIC_FS = R"(
#version 300 es
precision mediump float;
in vec3 vNormal;
in vec3 vPosition;
in vec2 vTexCoord;

uniform sampler2D uTexture;
uniform vec3 uColor;
uniform vec3 uLightDir;

out vec4 FragColor;

void main() {
    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(uLightDir);
    float diff = max(dot(normal, lightDir), 0.3);
    
    vec4 texColor = texture(uTexture, vTexCoord);
    vec3 finalColor = mix(uColor, texColor.rgb, 0.5) * diff;
    
    FragColor = vec4(finalColor, 1.0);
}
)";

Graphics::Graphics() {}

Graphics::~Graphics() {
    shutdown();
}

void Graphics::initialize(int width, int height) {
    screenWidth = width;
    screenHeight = height;

    renderer3D = std::make_unique<Renderer3D>();
    renderer2D = std::make_unique<Renderer2D>();

    renderer3D->initialize();
    renderer2D->initialize();

    setupDefaultShaders();

    glViewport(0, 0, screenWidth, screenHeight);
}

void Graphics::shutdown() {
    if (renderer3D) renderer3D->shutdown();
    if (renderer2D) renderer2D->shutdown();
    
    for (auto& pair : shaders) {
        pair.second->destroy();
    }
    shaders.clear();
}

void Graphics::resize(int width, int height) {
    screenWidth = width;
    screenHeight = height;
    glViewport(0, 0, screenWidth, screenHeight);
}

std::shared_ptr<Shader> Graphics::getShader(const std::string& name) {
    auto it = shaders.find(name);
    if (it != shaders.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<Shader> Graphics::createShader(const std::string& name, const std::string& vertSource, const std::string& fragSource) {
    auto shader = std::make_shared<Shader>();
    if (shader->compile(vertSource, fragSource)) {
        shaders[name] = shader;
        return shader;
    }
    return nullptr;
}

void Graphics::setupDefaultShaders() {
    createShader("basic", BASIC_VS, BASIC_FS);
}

void Graphics::renderFrame(Scene* scene) {
    if (!scene) return;

    renderer3D->beginFrame();
    renderScene(scene);
    renderer3D->endFrame();
}

void Graphics::renderScene(Scene* scene) {
    auto camera = scene->getMainCamera();
    if (!camera) return;

    auto basicShader = getShader("basic");
    if (!basicShader) return;

    mat4 view = camera->getViewMatrix();
    mat4 projection = camera->getProjectionMatrix(screenWidth, screenHeight);

    basicShader->use();
    basicShader->setMat4("uView", view);
    basicShader->setMat4("uProjection", projection);
    basicShader->setVec3("uLightDir", vec3(1.0f, 1.0f, 1.0f));
    basicShader->setVec3("uColor", vec3(1.0f, 1.0f, 1.0f));

    auto root = scene->getRootNode();
    if (root) {
        renderNode(root.get(), basicShader.get());
    }
}

void Graphics::renderNode(Node* node, Shader* shader) {
    if (!node || !shader) return;

    if (node->getNodeType() == NodeType::Mesh) {
        auto mesh = dynamic_cast<Mesh*>(node);
        if (mesh) {
            shader->setMat4("uModel", node->getTransform().getWorldMatrix());
            renderer3D->renderCube(node->getTransform().getWorldMatrix(), std::shared_ptr<Shader>(shader));
        }
    }

    for (const auto& child : node->getChildren()) {
        renderNode(child.get(), shader);
    }
}

}
