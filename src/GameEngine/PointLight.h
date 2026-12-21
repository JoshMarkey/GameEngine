#pragma once

#include "Component.h"
#include <glm/glm.hpp>

namespace myengine
{
    struct PointLight : Component
    {
    public:
        void onInitialise() override;

        float getBrightness();
        void setBrightness(float brightness);

        glm::vec3 getColour();
        void setColour(glm::vec3 colour);

        glm::vec3 getAttenuation();
        void setAttenuation(float constant, float linear, float quadratic);

    private:
        float m_brightness = 1.0f;

        glm::vec3 m_colour = glm::vec3(1.0f);

        glm::vec3 m_attenuation =
            glm::vec3(1.0f, 0.03f, 0.004f);
    };
}