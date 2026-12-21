#pragma once
#include "Component.h"
#include "Collider.h"
#include "Physics.h"

namespace myengine
{
    struct RigidBody : Component
    {
    public:
        void setMass(float _mass);
        void onPhysicsTick() override;
        void init();
        void applyImpulse(glm::vec3 impulse);

        ~RigidBody();

    private:
        float m_mass = 1.0f;

        std::shared_ptr<Collider> m_collider;
        std::weak_ptr<Physics> m_physics;

        btDefaultMotionState* m_motionState = nullptr;
        btRigidBody* m_body = nullptr;
    };
}