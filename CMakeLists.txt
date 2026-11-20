cmake_minimum_required(VERSION 3.29)
project(RawEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(imgui imgui/backends)

# Add source files for ImGui
set(IMGUI_SOURCES
        imgui/imgui.cpp
        imgui/imgui_draw.cpp
        imgui/imgui_demo.cpp
        imgui/imgui_tables.cpp
        imgui/imgui_widgets.cpp
        imgui/backends/imgui_impl_glfw.cpp
        imgui/backends/imgui_impl_opengl3.cpp
        core/Data/texture.cpp
        core/Data/texture.h
        core/Objects/camera.cpp
        core/Objects/camera.h
        core/UserConfig.h
        core/Objects/Light.cpp
        core/Objects/Light.h
        core/Rendering/LightShaderData.cpp
        core/Rendering/LightShaderData.h
        core/Rendering/ModelRenderer.cpp
        core/Rendering/ModelRenderer.h
        core/Rendering/MatrixShaderData.cpp
        core/Rendering/MatrixShaderData.h
        core/Rendering/CameraShaderData.cpp
        core/Rendering/CameraShaderData.h
        core/Rendering/MaterialShaderData.cpp
        core/Rendering/MaterialShaderData.h
        core/Data/Material.cpp
        core/Data/Material.h
        core/Objects/SceneObject.cpp
        core/Objects/SceneObject.h
        core/Scene.cpp
        core/Scene.h
        core/Rendering/SkyboxRenderer.cpp
        core/Rendering/SkyboxRenderer.h
        core/Rendering/TimeShaderData.cpp
        core/Rendering/TimeShaderData.h
        core/Rendering/PostProcessEffect.cpp
        core/Rendering/PostProcessEffect.h
        core/Rendering/RenderPass.cpp
        core/Rendering/RenderPass.h
)

add_executable(RawEngine main.cpp
        ${IMGUI_SOURCES}
        core/assimpLoader.cpp
        core/assimpLoader.h
        core/Data/mesh.cpp
        core/Data/mesh.h
        core/vertex.h
        core/Objects/model.cpp
        core/Objects/model.h
)

add_custom_command(
        TARGET RawEngine PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders/
        ${CMAKE_CURRENT_BINARY_DIR}/shaders/)

add_custom_command(
        TARGET RawEngine PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/models/
        ${CMAKE_CURRENT_BINARY_DIR}/models/)

add_custom_command(
        TARGET RawEngine PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/textures/
        ${CMAKE_CURRENT_BINARY_DIR}/textures/)

add_custom_target(copy_shaders ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        ${CMAKE_CURRENT_BINARY_DIR}/shaders
        DEPENDS ${SHADER_FILES}
        COMMENT "Copying shaders..."
)

add_dependencies(RawEngine copy_shaders)

find_package(glad CONFIG REQUIRED)
target_link_libraries(RawEngine PRIVATE glad::glad)
find_package(glfw3 CONFIG REQUIRED)
target_link_libraries(RawEngine PRIVATE glfw)
find_package(glm CONFIG REQUIRED)
target_link_libraries(RawEngine PRIVATE glm::glm)
find_package(assimp CONFIG REQUIRED)
target_link_libraries(RawEngine PRIVATE assimp::assimp)
find_package(Stb REQUIRED)
target_include_directories(RawEngine PRIVATE ${Stb_INCLUDE_DIR})