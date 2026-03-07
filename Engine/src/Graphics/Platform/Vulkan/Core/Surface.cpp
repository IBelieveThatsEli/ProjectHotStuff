#include "Graphics/Platform/Vulkan/Renderer.hpp"

#include <GLFW/glfw3.h>

#include "Platform/Window/Window.hpp"

namespace graphics::platform::vulkan
{
	bool Renderer::CreateSurface()
	{
		return glfwCreateWindowSurface(m_instance, m_window->GetHandle(), nullptr, &m_surface) == VK_SUCCESS;
	}
}