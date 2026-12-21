#include <memory>
#include "GameEngine/Core.h"
#include "Scenes/LightingScene.h"
#include "Scenes/PhysicsScene.h"

#undef main

using namespace myengine;

int main()
{
    std::shared_ptr<Core> core = Core::initialise();

    LightingScene lightingScene;
    lightingScene.setup(core);

    //PhysicsScene physicsScene;
    //physicsScene.setup(core);

    core->run();

    return 0;
}