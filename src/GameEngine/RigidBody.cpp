#include "RigidBody.h"
#include "Entity.h"
#include "Transform.h"
#include "Core.h"

#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <stdexcept>

namespace myengine
{
    void RigidBody::setMass(float _mass)
    {
        if (m_body || _mass < 0.0f)
        {
            throw std::runtime_error("Invalid rigid body mass");
        }

        m_mass = _mass;
    }

    void RigidBody::init()
    {
        //Prevent duplicate initialisation
        if (m_body)
        {
            return;
        }

        m_collider = getEntity()->getComponent<Collider>();

        if (!m_collider || !m_collider->m_shape)
        {
            throw std::runtime_error("RigidBody requires a collider");
        }

        auto physics = getPhysics();

        if (!physics)
        {
            throw std::runtime_error("Physics world not initialised");
        }

        m_physics = physics;

        btCollisionShape* shape = m_collider->m_shape;

        //Mesh colliders must be static
        if (m_collider->m_isStatic)
        {
            m_mass = 0.0f;
        }

        btVector3 localInertia(0, 0, 0);

        if (m_mass > 0.0f)
        {
            shape->calculateLocalInertia(m_mass, localInertia);
        }

        //Get the entity's current transform
        auto transform = getEntity()->getTransform();

        glm::vec3 position = transform->getPosition();
        glm::vec3 rotation = glm::radians(transform->getRotation());

        glm::quat quaternion = glm::quat_cast(
            glm::eulerAngleXYZ(rotation.x, rotation.y, rotation.z)
        );

        btTransform physicsTransform;
        physicsTransform.setIdentity();

        physicsTransform.setOrigin(
            btVector3(position.x, position.y, position.z)
        );

        physicsTransform.setRotation(
            btQuaternion(quaternion.x, quaternion.y,
                quaternion.z, quaternion.w)
        );

        //Create the rigid body
        m_motionState = new btDefaultMotionState(physicsTransform);

        btRigidBody::btRigidBodyConstructionInfo rbInfo(
            m_mass, m_motionState, shape, localInertia
        );

        m_body = new btRigidBody(rbInfo);

        physics->addObject(m_body);
    }

    void RigidBody::onPhysicsTick()
    {
        if (!m_body || m_body->isStaticObject())
        {
            return;
        }

        btTransform physicsTransform;
        m_motionState->getWorldTransform(physicsTransform);

        //Synchronise position
        btVector3 position = physicsTransform.getOrigin();

        getEntity()->getTransform()->setPosition(
            glm::vec3(position.x(), position.y(), position.z())
        );

        //Convert Bullet quaternion to GLM quaternion
        btQuaternion rotation = physicsTransform.getRotation();

        glm::quat quaternion(
            rotation.w(),
            rotation.x(),
            rotation.y(),
            rotation.z()
        );

        //Convert back to the engine's Euler rotation format
        glm::vec3 euler;

        glm::extractEulerAngleXYZ(
            glm::mat4_cast(quaternion),
            euler.x, euler.y, euler.z
        );

        getEntity()->getTransform()->setRotation(
            glm::degrees(euler)
        );
    }

    RigidBody::~RigidBody()
    {
        if (auto physics = m_physics.lock())
        {
            physics->removeObject(m_body);
        }

        delete m_body;
        delete m_motionState;
    }

    void RigidBody::applyImpulse(glm::vec3 impulse)
    {
        if (!m_body)
        {
            return;
        }

        m_body->activate(true);

        m_body->applyCentralImpulse(
            btVector3(impulse.x, impulse.y, impulse.z)
        );
    }
}