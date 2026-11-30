//
// Created by Gebruiker on 11/20/2026.
//

#include "PostProcessEffect.h"

#include <iostream>
#include <ostream>

namespace core
{
    namespace rendering
    {
        PostProcessEffect::PostProcessEffect(int width, int height)
        {
            glGenFramebuffers(1, &this->fbo);
            glBindFramebuffer(GL_FRAMEBUFFER, this->fbo);
            for (int i = 0; i < 2; i++)
            {
                this->frameBufferTexture.push_back(0);
                glGenTextures(1, &this->frameBufferTexture.at(i));
                glBindTexture(GL_TEXTURE_2D, this->frameBufferTexture.at(i));
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, this->frameBufferTexture.at(i), 0);
            }

            unsigned int RBO;
            glGenRenderbuffers(1, &RBO);
            glBindRenderbuffer(GL_RENDERBUFFER, RBO);
            glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, RBO);

            unsigned int attachments[2] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 };
            glDrawBuffers(2, attachments);

            auto fboStatus = glCheckFramebufferStatus(GL_FRAMEBUFFER);
            if (fboStatus != GL_FRAMEBUFFER_COMPLETE)
            {
                std::cout << "Framebuffer status check failed: " << fboStatus << std::endl;
            }
            else
            {
                std::cout << "Framebuffer is complete" << std::endl;
            }
        }
    } // rendering
} // core