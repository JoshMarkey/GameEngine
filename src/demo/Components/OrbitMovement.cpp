#include "OrbitMovement.h"
#include "GameEngine/Entity.h"
#include "GameEngine/Transform.h"
#include <cmath>

void OrbitMovement::setup(
    glm::vec3 centre, float radius,
    float speed, float startingAngle)
{
    m_centre = centre;
    m_radius = radius;
    m_speed = speed;
    m_angle = startingAngle;

    updatePosition();
}

void OrbitMovement::onTick()
{
    m_angle += m_speed * DT();

    m_angle = std::fmod(m_angle, 360.0f);

    updatePosition();
}

void OrbitMovement::updatePosition()
{
    float radians = glm::radians(m_angle);

    glm::vec3 position = m_centre;

    position.x += std::cos(radians) * m_radius;
    position.z += std::sin(radians) * m_radius;

    getEntity()->getTransform()->setPosition(position);
}