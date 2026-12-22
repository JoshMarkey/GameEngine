#include "MeshCollider.h"
#include "Entity.h"
#include "Transform.h"
#include "ModelRenderer.h"

#include <stdexcept>

namespace myengine
{
    void MeshCollider::onInitialise()
    {
        m_isStatic = true;

        addTriangles();

        setSize(getEntity()->getTransform()->getScale());
    }

    void MeshCollider::addTriangles()
    {
        auto renderer = getEntity()->getComponent<ModelRenderer>();

        if (!renderer)
        {
            throw std::runtime_error(
                "MeshCollider requires a ModelRenderer"
            );
        }

        std::vector<bu::Face> faces = renderer->getFaces();

        if (faces.empty())
        {
            throw std::runtime_error(
                "MeshCollider requires a valid mesh"
            );
        }

        m_trimesh = new btTriangleMesh();

        // Add every triangle from the model
        for (const auto& face : faces)
        {
            btVector3 a(face.pa.x, face.pa.y, face.pa.z);
            btVector3 b(face.pb.x, face.pb.y, face.pb.z);
            btVector3 c(face.pc.x, face.pc.y, face.pc.z);

            m_trimesh->addTriangle(a, b, c);
        }

        m_shape = new btBvhTriangleMeshShape(m_trimesh, true);
    }

    void MeshCollider::setSize(glm::vec3 _s)
    {
        Collider::setSize(_s);

        if (m_shape)
        {
            m_shape->setLocalScaling(
                btVector3(_s.x, _s.y, _s.z)
            );
        }
    }

    MeshCollider::~MeshCollider()
    {
        delete m_shape;
        m_shape = nullptr;

        delete m_trimesh;
    }
}