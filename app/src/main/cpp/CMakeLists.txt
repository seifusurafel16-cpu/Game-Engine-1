cmake_minimum_required(VERSION 3.22.1)

project(GameEngineNative LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Download external dependencies
include(FetchContent)

# Fetch GLM
FetchContent_Declare(glm
    URL https://github.com/g-truc/glm/releases/download/0.9.9.8/glm-0.9.9.8.zip
    SOURCE_DIR ${CMAKE_CURRENT_BINARY_DIR}/glm-src
)

# Fetch nlohmann/json
FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.11.2/json.tar.xz
    SOURCE_DIR ${CMAKE_CURRENT_BINARY_DIR}/nlohmann_json-src
)

FetchContent_MakeAvailable(glm json)

add_library(gameengine_native SHARED
    native-lib.cpp
    engine/Engine.cpp
    engine/Application.cpp
    engine/Renderer.cpp
    engine/Input.cpp
    engine/AssetManager.cpp
    engine/Math.cpp
    engine/Scene.cpp
    engine/Time.cpp
    engine/Camera.cpp
    engine/Transform.cpp
    engine/Shader.cpp
    engine/ResourceManager.cpp
    engine/Graphics.cpp
    engine/GameObject.cpp
    engine/Sprite.cpp
)

find_library(ANDROID_LOG_LIB log)
find_library(ANDROID_GLES_LIB GLESv3)

target_include_directories(gameengine_native PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/engine
    ${CMAKE_CURRENT_BINARY_DIR}/glm-src
    ${CMAKE_CURRENT_BINARY_DIR}/nlohmann_json-src/include
)

target_link_libraries(gameengine_native
    PRIVATE
    ${ANDROID_GLES_LIB}
    ${ANDROID_LOG_LIB}
    android
)

set_target_properties(gameengine_native PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
