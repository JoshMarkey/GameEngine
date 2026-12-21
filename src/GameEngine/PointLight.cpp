#include "PointLight.h"
#include "Core.h"

namespace myengine
{
    void PointLight::onInitialise()
    {
        getCore()->m_lights.push_back(
            getEntity()->getComponent<PointLight>()
        );
    }

    float PointLight::getBrightness()
    {
        return m_brightness;
    }

    void PointLight::setBrightness(float brightness)
    {
        m_brightness = glm::max(brightness, 0.0f);
    }

    glm::vec3 PointLight::getColour()
    {
        return m_colour;
    }

    void PointLight::setColour(glm::vec3 colour)
    {
        m_colour = glm::clamp(
            colour, glm::vec3(0), glm::vec3(1)
        );
    }

    glm::vec3 PointLight::getAttenuation()
    {
        return m_attenuation;
    }

    void PointLight::setAttenuation(
        float constant, float linear, float quadratic)
    {
        m_attenuation = glm::vec3(
            glm::max(constant, 0.0001f),
            glm::max(linear, 0.0f),
            glm::max(quadratic, 0.0f)
        );
    }
}