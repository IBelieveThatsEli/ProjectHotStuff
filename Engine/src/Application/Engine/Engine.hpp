#pragma once

#include <memory>

namespace platform
{
	class Window;
}

namespace graphics
{
	class IRenderer;
}

namespace application
{
	class Engine final
	{
	public:
		static Engine& Get();

		Engine();
		~Engine();

		[[nodiscard]] bool Initialize();

		void Run();

		[[nodiscard]] bool RequestClose() const noexcept;
	private:
		std::unique_ptr<graphics::IRenderer> m_renderer;
		std::unique_ptr<platform::Window> m_window;
	};
}