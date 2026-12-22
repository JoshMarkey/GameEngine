#pragma once

#include "GameEngine/Core.h"

enum class SceneType
{
    Physics,
    Lighting,
    Rendering
};

class SceneManager
{
public:
    SceneManager(std::shared_ptr<myengine::Core> core);

    void loadScene(SceneType scene);
    void update();

private:
    std::weak_ptr<myengine::Core> m_core;

    SceneType m_currentScene = SceneType::Physics;
};