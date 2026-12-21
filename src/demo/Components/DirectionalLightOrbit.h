#pragma once

#include "GameEngine/Component.h"

class DirectionalLightOrbit : public myengine::Component
{
public:
    void setup(float speed, float startingAngle);
    void onTick() override;

private:
    void updateDirection();

    float m_speed = 0.0f;
    float m_angle = 0.0f;
};