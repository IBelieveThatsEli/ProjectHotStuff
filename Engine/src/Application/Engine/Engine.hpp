#pragma once

#include <memory>

#include "Core/Utils/Time/Time.hpp"
#include "Graphics/RHI/Renderer.hpp"

namespace platform
{
	class Window;
}

namespace application
{
	class Engine final
	{
	public:
		static Engine& Get();

		Engine();
		~Engine();

		[[nodiscard]] bool Initialize(graphics::rhi::Renderer::API api = graphics::rhi::Renderer::API::OpenGL);

		void Run();

		[[nodiscard]] bool RequestClose() const noexcept;
	private:
		std::unique_ptr<graphics::rhi::Renderer> m_renderer{ nullptr };
		std::unique_ptr<platform::Window> m_window{ nullptr };
		utils::Time m_time;
	};
}