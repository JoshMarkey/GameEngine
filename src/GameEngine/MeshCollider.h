#pragma once
#include "Collider.h"

namespace myengine
{
    struct MeshCollider : Collider
    {
    public:
        ~MeshCollider();

        void onInitialise() override;
        void setSize(glm::vec3 _s) override;

    private:
        void addTriangles();

        btTriangleMesh* m_trimesh = nullptr;
    };
}