#include "Renderer.hpp"

#include "Graphics/Platform/OpenGL/Renderer.hpp"

namespace graphics::rhi
{
	std::unique_ptr<Renderer> Renderer::CreateRenderer()
	{
		return std::make_unique<platform::opengl::Renderer>();
	}
}