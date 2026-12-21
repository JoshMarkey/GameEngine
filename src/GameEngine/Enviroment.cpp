#include "Enviroment.h"

#ifndef _WIN32
#include <sys/time.h>
#endif

namespace myengine
{
    void Enviroment::initialise()
    {
#ifdef _WIN32
        QueryPerformanceFrequency(&m_frequency);
        QueryPerformanceCounter(&m_lastTime);
#else
        struct timeval tv = { 0 };
        gettimeofday(&tv, NULL);

        m_lastTime = tv.tv_sec + tv.tv_usec / 1000000.0;
#endif

        m_deltaTime = 0.0;
    }

    void Enviroment::onTick()
    {
#ifdef _WIN32
        LARGE_INTEGER curr;
        QueryPerformanceCounter(&curr);

        m_deltaTime =
            (double)(curr.QuadPart - m_lastTime.QuadPart)
            / m_frequency.QuadPart;

        m_lastTime = curr;
#else
        struct timeval tv = { 0 };
        gettimeofday(&tv, NULL);

        double curr = tv.tv_sec + tv.tv_usec / 1000000.0;

        m_deltaTime = curr - m_lastTime;
        m_lastTime = curr;
#endif
    }

    float Enviroment::DT()
    {
        return (float)m_deltaTime;
    }
}