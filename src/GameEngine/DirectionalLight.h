#pragma once

#include "Component.h"
#include <glm/glm.hpp>

namespace myengine
{
    struct DirectionalLight : Component
    {
    public:
        void onInitialise() override;

        void setDirection(glm::vec3 direction);
        glm::vec3 getDirection();

        void setBrightness(float brightness);
        float getBrightness();
        void setShadowRegion(glm::vec3 center, float extent);
        glm::mat4 getLightSpaceMatrix();

    private:
        glm::vec3 m_direction = glm::vec3(0, -1, 0);
        float m_brightness = 1.0f;
        glm::vec3 m_shadowCenter = glm::vec3(0);
        float m_shadowExtent = 25.0f;
    };
}