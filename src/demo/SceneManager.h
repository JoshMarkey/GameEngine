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

    void startPlayback(bool preview = false);
    void stopPlayback();

    bool isPlaying() const;

private:
    void updatePlayback();
    void updateHUDControls();

    std::weak_ptr<myengine::Core> m_core;

    SceneType m_currentScene = SceneType::Physics;

    bool m_playing = false;
    Uint64 m_sceneStartTime = 0;
    bool m_previewMode = false;
};