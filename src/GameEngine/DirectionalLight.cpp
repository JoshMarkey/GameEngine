#include "DirectionalLight.h"
#include "Core.h"
#include <glm/ext.hpp>
#include "Entity.h"

namespace myengine
{
    void DirectionalLight::onInitialise()
    {
        getCore()->m_directionalLight =
            getEntity()->getComponent<DirectionalLight>();
    }

    void DirectionalLight::setDirection(glm::vec3 direction)
    {
        if (glm::length(direction) > 0.0f)
        {
            m_direction = glm::normalize(direction);
        }
    }

    glm::vec3 DirectionalLight::getDirection()
    {
        return m_direction;
    }

    void DirectionalLight::setBrightness(float brightness)
    {
        m_brightness = glm::max(brightness, 0.0f);
    }

    float DirectionalLight::getBrightness()
    {
        return m_brightness;
    }

    void DirectionalLight::setShadowRegion(glm::vec3 center, float extent)
    {
        m_shadowCenter = center;

        if (extent > 0.0f)
        {
            m_shadowExtent = extent;
        }
    }

    glm::mat4 DirectionalLight::getLightSpaceMatrix()
    {
        glm::vec3 lightPosition =
            m_shadowCenter - m_direction * m_shadowExtent * 2.0f;

        glm::vec3 up = glm::vec3(0, 1, 0);

        if (glm::abs(glm::dot(m_direction, up)) > 0.99f)
        {
            up = glm::vec3(0, 0, 1);
        }

        glm::mat4 view = glm::lookAt(
            lightPosition,
            m_shadowCenter,
            up
        );

        glm::mat4 projection = glm::ortho(
            -m_shadowExtent,
            m_shadowExtent,
            -m_shadowExtent,
            m_shadowExtent,
            0.1f,
            m_shadowExtent * 4.0f
        );

        return projection * view;
    }
}