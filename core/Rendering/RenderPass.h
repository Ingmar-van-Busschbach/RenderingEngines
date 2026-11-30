//
// Created by Gebruiker on 11/20/2026.
//

#pragma once
#include "PostProcessEffect.h"
#include "../Data/mesh.h"

namespace core
{
    namespace rendering
    {
        class RenderPass
        {
        public:
            PostProcessEffect* postProcessBuffer1;
            PostProcessEffect* postProcessBuffer2;
            int index;
            Mesh postProcessingQuad;

            RenderPass(PostProcessEffect* postProcessBuffer1, PostProcessEffect* postProcessBuffer2);
            void Render(GLuint shaderProgram, bool horizontal = true, bool finalPass = false);
        };
    } // rendering
} // core
