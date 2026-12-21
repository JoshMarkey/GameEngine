#pragma once
#include <string>
#include <memory>
#include "GameEngine/Core.h"

class PhysicsScene
{
public:
    void setup(std::shared_ptr<myengine::Core> core);
private:
    std::shared_ptr<myengine::Entity> createBox(
        std::shared_ptr<myengine::Core> core,
        glm::vec3 position,
        glm::vec3 size,
        float mass,
        const std::string& texture = "blue.png",
        glm::vec3 rotation = glm::vec3(0)
    );
};