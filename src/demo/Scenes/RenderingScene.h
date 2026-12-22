#pragma once

#include "GameEngine/Core.h"
#include "GameEngine/Material.h"
#include <string>

class RenderingScene
{
public:
    void setup(std::shared_ptr<myengine::Core> core);

private:
    std::shared_ptr<myengine::Entity> createModel(
        std::shared_ptr<myengine::Core> core,
        const std::string& modelPath,
        const std::string& texturePath,
        glm::vec3 position,
        glm::vec3 scale,
        const myengine::Material& material,
        glm::vec3 rotation = glm::vec3(0)
    );
};