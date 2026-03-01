#include "Engine.hpp"

#include "Platform/Window/Window.hpp"
#include "Graphics/OpenGL/Renderer/Renderer.hpp"

#include <print>
using namespace std;

namespace application
{
	Engine& Engine::Get()
	{
		static Engine instance;
		return instance;
	}
	Engine::Engine()
	{
		m_window = std::make_unique<platform::Window>(platform::Window::Description{});
		m_renderer = std::make_unique<graphics::opengl::Renderer>(*m_window);
	}
	Engine::~Engine()
	{
		if (m_window)
		{
			m_window.reset();
		}
	}
	bool Engine::Initialize()
	{
		if (!m_window->Initialize())
			return false;

		if (!m_renderer->Initialize())
			return false;

		return true;
	}
	void Engine::Run()
	{
		m_window->PollEvents();

		m_renderer->BeginFrame();
		m_renderer->EndFrame();
	}
	bool Engine::RequestClose() const noexcept
	{
		return m_window->ShouldClose();
	}
}