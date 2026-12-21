#pragma once

#ifdef _WIN32
#include <Windows.h>
#endif

namespace myengine
{
    struct Core;

    struct Enviroment
    {
        friend Core;

#ifdef _WIN32
        LARGE_INTEGER m_lastTime;
        LARGE_INTEGER m_frequency;
#else
        double m_lastTime;
#endif

        double m_deltaTime = 0.0;

        void onTick();
        void initialise();

    public:
        float DT();
    };
}