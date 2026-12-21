#pragma once

#include <GL/glew.h>

namespace graphics
{
    struct ShadowMap
    {
    public:
        ShadowMap(int resolution);
        ~ShadowMap();

        ShadowMap(const ShadowMap&) = delete;
        ShadowMap& operator=(const ShadowMap&) = delete;

        void bind();
        void unbind();

        GLuint getTexture() const;
        int getResolution() const;

    private:
        GLuint m_framebuffer = 0;
        GLuint m_depthTexture = 0;

        int m_resolution;

        GLint m_previousFramebuffer;
        GLint m_previousViewport[4];
    };
}