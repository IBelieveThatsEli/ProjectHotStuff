#include "Window.hpp"

#include <GLFW/glfw3.h>
#include <print>

namespace platform
{
	Window::Window(Description& description)
		: m_description(description)
	{}
	Window::Window(Description&& description)
		: m_description(std::move(description))
	{}
	Window::~Window()
	{
		if (m_handle)
		{
			glfwDestroyWindow(m_handle);
			m_handle = nullptr;
		}
		glfwTerminate();
	}
	bool Window::Initialize()
	{
		if (!glfwInit())
		{
			std::fprintf(stderr, "Failed to initialize GLFW.\n");
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

		m_handle = glfwCreateWindow(m_description.width, m_description.height, m_description.title.c_str(), nullptr, nullptr);
		if (!m_handle)
		{
			std::fprintf(stderr, "Failed to create GLFW window.\n");
			glfwTerminate();
			return false;
		}

		glfwMakeContextCurrent(m_handle);

		return true;
	}
	void Window::PollEvents() const
	{
		glfwPollEvents();
	}
	void Window::SwapBuffers() const
	{
		glfwSwapBuffers(m_handle);
	}
	bool Window::ShouldClose() const
	{
		return glfwWindowShouldClose(m_handle) == GLFW_TRUE;
	}
}