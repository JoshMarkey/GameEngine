#pragma once

namespace myengine
{
    struct Material
    {
        float ambientStrength = 0.35f;
        float diffuseStrength = 0.8f;
        float specularStrength = 0.12f;
        float shininess = 32.0f;
    };
}