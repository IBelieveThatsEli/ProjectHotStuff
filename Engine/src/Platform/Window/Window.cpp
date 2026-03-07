#include "Window.hpp"

#include "EventBridge.hpp"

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
	bool Window::Initialize(bool useVulkan)
	{
		if (!glfwInit())
		{
			std::fprintf(stderr, "Failed to initialize GLFW.\n");
			return false;
		}

		if (useVulkan)
		{
			glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		}
		else
		{
			glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
			glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
			glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
			glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
		}

		m_handle = glfwCreateWindow(m_description.width, m_description.height, m_description.title.c_str(), nullptr, nullptr);
		if (!m_handle)
		{
			std::fprintf(stderr, "Failed to create GLFW window.\n");
			glfwTerminate();
			return false;
		}

		if (!useVulkan)
			glfwMakeContextCurrent(m_handle);

		glfwSetWindowUserPointer(m_handle, this);

		glfwSetFramebufferSizeCallback(m_handle, [](GLFWwindow* window, int width, int height)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::FramebufferCallback(width, height);
			}
		});

		glfwSetKeyCallback(m_handle, [](GLFWwindow* window, int key, int scancode, int action, int mods)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::KeyCallback(key, scancode, action, mods);
			}
		});

		glfwSetCursorPosCallback(m_handle, [](GLFWwindow* window, double x, double y)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::CursorPosCallback(x, y);
			}
		});

		glfwSetCursorEnterCallback(m_handle, [](GLFWwindow* window, int entered)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::CursorEnterCallback(entered);
			}
		});

		glfwSetMouseButtonCallback(m_handle, [](GLFWwindow* window, int mousebutton, int action, int mods)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::MouseButtonCallback(mousebutton, action, mods);
			}
		});

		glfwSetScrollCallback(m_handle, [](GLFWwindow* window, double x, double y)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::ScrollCallback(x, y);
			}
		});

		glfwSetWindowCloseCallback(m_handle, [](GLFWwindow* window)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::WindowCloseCallback();
			}
		});

		glfwSetWindowFocusCallback(m_handle, [](GLFWwindow* window, int focused)
		{
			auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
			if (self)
			{
				eventbridge::WindowFocusCallback(focused);
			}
		});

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
	GLFWwindow* Window::GetHandle() noexcept
	{
		return m_handle;
	}
	std::int32_t Window::GetWidth() const noexcept
	{
		return m_description.width;
	}
	std::int32_t Window::GetHeight() const noexcept
	{
		return m_description.height;
	}
}