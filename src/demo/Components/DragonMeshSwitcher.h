#pragma once

#include "GameEngine/Component.h"
#include <string>

class DragonMeshSwitcher : public myengine::Component
{
public:
    void setup();
    void onTick() override;

private:
    std::string m_highDetailPath =
        "../resources/Models/Dragon/Dragon871k.obj";

    std::string m_lowDetailPath =
        "../resources/Models/Dragon/Dragon48k.obj";

    bool m_wireframe = false;
    bool m_firstUpdate = true;
};