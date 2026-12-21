#include "BoxCollider.h"
#include "Entity.h"
#include "Transform.h"

namespace myengine
{
    void BoxCollider::onInitialise()
    {
        //Create a unit cube collider
        m_shape = new btBoxShape(
            btVector3(0.5f, 0.5f, 0.5f)
        );

        m_isStatic = false;

        //Match the entity's scale
        setSize(getEntity()->getTransform()->getScale());
    }

    void BoxCollider::setSize(glm::vec3 _s)
    {
        Collider::setSize(_s);

        if (m_shape)
        {
            m_shape->setLocalScaling(
                btVector3(_s.x, _s.y, _s.z)
            );
        }
    }
}