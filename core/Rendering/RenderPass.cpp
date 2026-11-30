//
// Created by Gebruiker on 11/20/2026.
//

#include "RenderPass.h"

namespace core
{
    namespace rendering
    {
        RenderPass::RenderPass(PostProcessEffect* postProcessBuffer1, PostProcessEffect* postProcessBuffer2) : postProcessingQuad(Mesh::generateQuad())
        {
            this->postProcessBuffer1 = postProcessBuffer1;
            this->postProcessBuffer2 = postProcessBuffer2;
            this->index = 0;
        }

        void RenderPass::Render(GLuint shaderProgram, bool horizontal, bool finalPass)
        {
            GLuint postProcessBufferObject;
            std::vector<GLuint> postProcessWriteTexture;
            if (this->index == 0)
            {
                this->index = 1;
                postProcessBufferObject = this->postProcessBuffer2->fbo;
                postProcessWriteTexture = this->postProcessBuffer1->frameBufferTexture;
            }
            else
            {
                this->index = 0;
                postProcessBufferObject = this->postProcessBuffer1->fbo;
                postProcessWriteTexture = this->postProcessBuffer2->frameBufferTexture;
            }
            if (finalPass)
            {
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
            }
            else
            {
                glBindFramebuffer(GL_FRAMEBUFFER, postProcessBufferObject);
            }
            glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            glUseProgram(shaderProgram);
            GLint textureUniform = glGetUniformLocation(shaderProgram, "frameBufferTexture");
            GLint depthTextureUniform = glGetUniformLocation(shaderProgram, "brightTexture");
            GLint horizontalBlurUniform = glGetUniformLocation(shaderProgram, "horizontal");
            glDisable(GL_DEPTH_TEST);
            glActiveTexture(GL_TEXTURE0);
            glUniform1i(textureUniform, 0);
            glBindTexture(GL_TEXTURE_2D, postProcessWriteTexture.at(0));
            glActiveTexture(GL_TEXTURE1);
            glUniform1i(depthTextureUniform, 1);
            glBindTexture(GL_TEXTURE_2D, postProcessWriteTexture.at(1));
            glUniform1i(horizontalBlurUniform, horizontal);
            this->postProcessingQuad.render();
        }
    } // rendering
} // core