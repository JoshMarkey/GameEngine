#include "SceneManager.h"

#include "Scenes/PhysicsScene.h"
#include "Scenes/LightingScene.h"
#include "Scenes/RenderingScene.h"
#include "Components/DemoHUD.h"

#include "GameEngine/Enviroment.h"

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

        SDL_SetWindowTitle(
            core->getWindow(), "GameEngine - Physics");

        break;
    }

    case SceneType::Lighting:
    {
        LightingScene lightingScene;
        lightingScene.setup(core);

        SDL_SetWindowTitle(
            core->getWindow(), "GameEngine - Lighting");

        break;
    }

    case SceneType::Rendering:
    {
        RenderingScene renderingScene;
        renderingScene.setup(core);

        SDL_SetWindowTitle(
            core->getWindow(), "GameEngine - Rendering");

        break;
    }
    }

    m_currentScene = scene;

    updateHUDControls();

    // Prevent scene loading time from affecting delta time
    core->getEnviroment()->initialise();

    // Start playback timer after loading
    m_sceneStartTime = SDL_GetPerformanceCounter();
}

void SceneManager::update()
{
    std::shared_ptr<Core> core = m_core.lock();

    if (!core)
    {
        return;
    }

    std::shared_ptr<Input> input = core->getInput();

    // Toggle automatic playback
    // Toggle automatic playback
    if (input->getKeyDown(KeyCodes::p))
    {
        if (m_playing)
        {
            stopPlayback();
        }
        else
        {
            startPlayback();
        }

        return;
    }

    // Toggle short preview playback
    if (input->getKeyDown(KeyCodes::n4))
    {
        if (m_playing)
        {
            stopPlayback();
        }
        else
        {
            startPlayback(true);
        }

        return;
    }

    // Automatic scene sequencing
    if (m_playing)
    {
        updatePlayback();
        return;
    }

    // Manual scene controls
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
        if (m_currentScene != SceneType::Rendering)
        {
            loadScene(SceneType::Rendering);
        }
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

void SceneManager::startPlayback(bool preview)
{
    std::shared_ptr<Core> core = m_core.lock();

    if (!core)
    {
        return;
    }

    m_playing = true;
    m_previewMode = preview;

    core->setWireframe(false);

    if (m_previewMode)
    {
        loadScene(SceneType::Rendering);
    }
    else
    {
        loadScene(SceneType::Physics);
    }
}

void SceneManager::stopPlayback()
{
    m_playing = false;

    updateHUDControls();
}

bool SceneManager::isPlaying() const
{
    return m_playing;
}

void SceneManager::updatePlayback()
{
    std::shared_ptr<Core> core = m_core.lock();

    if (!core)
    {
        return;
    }

    double elapsedTime =
        (double)(SDL_GetPerformanceCounter() - m_sceneStartTime)
        / SDL_GetPerformanceFrequency();

    // Short portfolio preview
    if (m_previewMode)
    {
        switch (m_currentScene)
        {
        case SceneType::Rendering:

            // Switch to wireframe after 4 seconds
            if (elapsedTime >= 6.0)
            {
                core->setWireframe(false);

                loadScene(SceneType::Physics);
            }
            else if (elapsedTime >= 4.0)
            {
                core->setWireframe(true);
            }

            break;

        case SceneType::Physics:

            // Finish the preview
            if (elapsedTime >= 4.0)
            {
                stopPlayback();
            }

            break;

        default:
            stopPlayback();
            break;
        }

        return;
    }

    switch (m_currentScene)
    {
    case SceneType::Physics:

        if (elapsedTime >= 7.5)
        {
            loadScene(SceneType::Lighting);
        }

        break;

    case SceneType::Lighting:

        if (elapsedTime >= 12.0)
        {
            loadScene(SceneType::Rendering);
        }

        break;

    case SceneType::Rendering:

        // Switch dragon to wireframe
        if (elapsedTime >= 10.0)
        {
            core->setWireframe(true);
        }

        // Finish playback
        if (elapsedTime >= 16.0)
        {
            stopPlayback();
        }

        break;
    }
}

void SceneManager::updateHUDControls()
{
    std::shared_ptr<Core> core = m_core.lock();

    if (!core)
    {
        return;
    }

    std::vector<std::shared_ptr<DemoHUD>> huds;
    core->find<DemoHUD>(huds);

    for (const std::shared_ptr<DemoHUD>& hud : huds)
    {
        hud->setShowControls(!m_playing);
    }
}