#pragma once

#include "Graphics/IRenderer/IRenderer.hpp"

namespace platform
{
	class Window;
}

namespace graphics::opengl
{
	class Renderer final : public IRenderer
	{
	public:
		Renderer(platform::Window& window);
		~Renderer() override = default;

		[[nodiscard]] bool Initialize() override;

		void BeginFrame() override {};
		void BeginFrame(float dt);
		void EndFrame() override;

	private:
		platform::Window& m_window;
	};
}