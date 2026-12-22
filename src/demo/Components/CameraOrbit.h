#pragma once

#include "GameEngine/Component.h"
#include <glm/glm.hpp>

class CameraOrbit : public myengine::Component
{
public:
    void setup(
        glm::vec3 centre,
        glm::vec3 target,
        float radius,
        float speed,
        float startingAngle
    );

    void onTick() override;

private:
    void updatePosition();

    glm::vec3 m_centre = glm::vec3(0);
    glm::vec3 m_target = glm::vec3(0);

    float m_radius = 0.0f;
    float m_speed = 0.0f;
    float m_angle = 0.0f;
};