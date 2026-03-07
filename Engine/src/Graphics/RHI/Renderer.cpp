#include "Renderer.hpp"

#include "Graphics/Platform/OpenGL/Renderer.hpp"
#include "Graphics/Platform/Vulkan/Renderer.hpp"

namespace graphics::rhi
{
	std::unique_ptr<Renderer> Renderer::CreateRenderer(API api)
	{
        switch (api)
        {
        case API::OpenGL: return std::make_unique<graphics::platform::opengl::Renderer>();
        case API::Vulkan: return std::make_unique<graphics::platform::vulkan::Renderer>();
        default:          return nullptr;
        };
	}
}