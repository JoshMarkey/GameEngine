#include "SceneManager.h"
#include "Scenes/PhysicsScene.h"
#include "Scenes/LightingScene.h"
#include "GameEngine/Enviroment.h"
#include "Scenes/RenderingScene.h"

using namespace myengine;

SceneManager::SceneManager(std::shared_ptr<Core> core)
{
    m_core = core;
}

void SceneManager::loadScene(SceneType scene)
{
    std::shared_ptr<Core> core = m_core.lock();

    if (!core)
    {
        return;
    }

    core->clearScene();

    switch (scene)
    {
    case SceneType::Physics:
    {
        PhysicsScene physicsScene;
        physicsScene.setup(core);

        SDL_SetWindowTitle(core->getWindow(), "GameEngine - Physics");
        break;
    }

    case SceneType::Lighting:
    {
        LightingScene lightingScene;
        lightingScene.setup(core);

        SDL_SetWindowTitle(core->getWindow(), "GameEngine - Lighting");
        break;
    }
    case SceneType::Rendering:
    {
        RenderingScene renderingScene;
        renderingScene.setup(core);
        break;
    }
    }

    m_currentScene = scene;

    // Prevent scene loading time from affecting delta time
    core->getEnviroment()->initialise();
}

void SceneManager::update()
{
    std::shared_ptr<Core> core = m_core.lock();

    if (!core)
    {
        return;
    }

    std::shared_ptr<Input> input = core->getInput();

    if (input->getKeyDown(KeyCodes::n1))
    {
        if (m_currentScene != SceneType::Physics)
        {
            loadScene(SceneType::Physics);
        }
    }
    else if (input->getKeyDown(KeyCodes::n2))
    {
        if (m_currentScene != SceneType::Lighting)
        {
            loadScene(SceneType::Lighting);
        }
    }
    else if (input->getKeyDown(KeyCodes::n3))
    {
        loadScene(SceneType::Rendering);
    }
    else if (input->getKeyDown(KeyCodes::r))
    {
        loadScene(m_currentScene);
    }
    if (input->getKeyDown(KeyCodes::f))
    {
        core->setWireframe(!core->isWireframe());
    }
}