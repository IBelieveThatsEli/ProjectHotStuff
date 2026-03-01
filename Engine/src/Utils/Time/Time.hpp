#pragma once

#include <chrono>
#include <cstdint>

namespace utils
{
	class Time final
	{
    public:
        Time() = default;

        // Initialize/reset the timer (call once at engine start)
        void Initialize();

        // Update delta time (call once per frame, typically in Engine::Update)
        void Update();

        // Get time elapsed since last frame (in seconds)
        [[nodiscard]] double GetDeltaTime() const { return m_deltaTime; }

        // Get total elapsed time since Initialize (in seconds)
        [[nodiscard]] double GetElapsedTime() const { return m_elapsedTime; }

        // Get frame count since start
        [[nodiscard]] std::uint64_t GetFrameCount() const { return m_frameCount; }

        // Get current FPS (updated every second)
        [[nodiscard]] float GetFPS() const { return m_fps; }

    private:
        double m_deltaTime = 0.0f;
        double m_elapsedTime = 0.0f;
        std::chrono::high_resolution_clock::time_point m_lastFrameTime;
        std::uint64_t m_frameCount = 0;

        // For FPS calculation
        float m_fps = 0.0f;
        float m_fpsAccumulator = 0.0f;
        std::uint32_t m_fpsFrameCount = 0;
    };
}