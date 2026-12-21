#include "ShadowMap.h"
#include <stdexcept>

namespace graphics
{
    ShadowMap::ShadowMap(int resolution)
    {
        m_resolution = resolution;

        GLint previousFramebuffer;
        GLint previousTexture;

        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previousFramebuffer);
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);

        // Create framebuffer
        glGenFramebuffers(1, &m_framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);

        // Create depth texture
        glGenTextures(1, &m_depthTexture);
        glBindTexture(GL_TEXTURE_2D, m_depthTexture);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_DEPTH_COMPONENT24,
            m_resolution,
            m_resolution,
            0,
            GL_DEPTH_COMPONENT,
            GL_UNSIGNED_INT,
            nullptr
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        // Attach depth texture to framebuffer
        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            GL_DEPTH_ATTACHMENT,
            GL_TEXTURE_2D,
            m_depthTexture,
            0
        );

        // No colour attachment is required
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

        glBindTexture(GL_TEXTURE_2D, previousTexture);
        glBindFramebuffer(GL_FRAMEBUFFER, previousFramebuffer);

        if (status != GL_FRAMEBUFFER_COMPLETE)
        {
            glDeleteFramebuffers(1, &m_framebuffer);
            glDeleteTextures(1, &m_depthTexture);

            throw std::runtime_error("Failed to create shadow framebuffer");
        }
    }

    ShadowMap::~ShadowMap()
    {
        glDeleteFramebuffers(1, &m_framebuffer);
        glDeleteTextures(1, &m_depthTexture);
    }

    void ShadowMap::bind()
    {
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &m_previousFramebuffer);
        glGetIntegerv(GL_VIEWPORT, m_previousViewport);

        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
        glViewport(0, 0, m_resolution, m_resolution);

        glDepthMask(GL_TRUE);
        glClear(GL_DEPTH_BUFFER_BIT);
    }

    void ShadowMap::unbind()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_previousFramebuffer);

        glViewport(
            m_previousViewport[0],
            m_previousViewport[1],
            m_previousViewport[2],
            m_previousViewport[3]
        );
    }

    GLuint ShadowMap::getTexture() const
    {
        return m_depthTexture;
    }

    int ShadowMap::getResolution() const
    {
        return m_resolution;
    }
}