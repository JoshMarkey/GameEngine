#include "CameraOrbit.h"

#include "GameEngine/Core.h"
#include "GameEngine/Camera.h"
#include "GameEngine/Entity.h"
#include "GameEngine/Transform.h"

#include <cmath>

using namespace myengine;

void CameraOrbit::setup(
    glm::vec3 centre,
    glm::vec3 target,
    float radius,
    float speed,
    float startingAngle)
{
    m_centre = centre;
    m_target = target;
    m_radius = radius;
    m_speed = speed;
    m_angle = startingAngle;

    updatePosition();
}

void CameraOrbit::onTick()
{
    m_angle += m_speed * DT();

    m_angle = std::fmod(m_angle, 360.0f);

    updatePosition();
}

void CameraOrbit::updatePosition()
{
    float radians = glm::radians(m_angle);

    glm::vec3 position = m_centre;

    position.x += std::cos(radians) * m_radius;
    position.z += std::sin(radians) * m_radius;

    std::shared_ptr<Camera> camera =
        getCore()->getPrimaryCam();

    camera->getEntity()->getTransform()->setPosition(position);
    camera->targetPos = m_target;
}