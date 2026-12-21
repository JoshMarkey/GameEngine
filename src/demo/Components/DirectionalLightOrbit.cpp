#include "DirectionalLightOrbit.h"
#include "GameEngine/DirectionalLight.h"
#include "GameEngine/Entity.h"
#include <cmath>

using namespace myengine;

void DirectionalLightOrbit::setup(float speed, float startingAngle)
{
    m_speed = speed;
    m_angle = startingAngle;

    updateDirection();
}

void DirectionalLightOrbit::onTick()
{
    m_angle += m_speed * DT();
    m_angle = std::fmod(m_angle, 360.0f);

    updateDirection();
}

void DirectionalLightOrbit::updateDirection()
{
    float radians = glm::radians(m_angle);

    glm::vec3 direction(
        std::cos(radians) * 0.65f,
        -1.0f,
        std::sin(radians) * 0.65f
    );

    getEntity()->getComponent<DirectionalLight>()
        ->setDirection(direction);
}