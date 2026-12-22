#include <memory>
#include "GameEngine/Core.h"
#include "SceneManager.h"

#undef main

using namespace myengine;

int main()
{
    std::shared_ptr<Core> core = Core::initialise();

    std::shared_ptr<SceneManager> sceneManager =
        std::make_shared<SceneManager>(core);

    sceneManager->loadScene(SceneType::Rendering);

    core->setFrameStartCallback([sceneManager]()
        {
            sceneManager->update();
        });

    core->run();

    return 0;
}