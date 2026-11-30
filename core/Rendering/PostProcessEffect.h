//
// Created by Gebruiker on 11/20/2026.
//

#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace core
{
    namespace rendering
    {
        class PostProcessEffect
        {
        public:
            std::vector<GLuint> frameBufferTexture;
            GLuint fbo;
            PostProcessEffect(int width, int height);
        };
    } // rendering
} // core
