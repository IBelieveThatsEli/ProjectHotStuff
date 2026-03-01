#include "Time.hpp"

namespace utils
{
    void Time::Initialize()
    {
        m_lastFrameTime = std::chrono::high_resolution_clock::now();
        m_elapsedTime = 0.0f;
        m_deltaTime = 0.0f;
        m_frameCount = 0;
    }
    void Time::Update()
    {
        const auto currentTime = std::chrono::high_resolution_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::duration<double>>(currentTime - m_lastFrameTime);
        m_deltaTime = duration.count();
        m_lastFrameTime = currentTime;

        m_elapsedTime += m_deltaTime;
        ++m_frameCount;

        // Update FPS counter every second
        m_fpsAccumulator += m_deltaTime;
        ++m_fpsFrameCount;

        if (m_fpsAccumulator >= 1.0f)
        {
            m_fps = static_cast<float>(m_fpsFrameCount) / m_fpsAccumulator;
            m_fpsAccumulator = 0.0f;
            m_fpsFrameCount = 0;
        }
    }
}