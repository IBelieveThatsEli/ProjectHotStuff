#include "Engine.hpp"

#include "Platform/Window/Window.hpp"
#include "Graphics/Platform/OpenGL/Renderer.hpp"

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
		m_renderer = std::make_unique<graphics::platform::opengl::Renderer>();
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

		if (!m_renderer->Initialize(m_window.get()))
			return false;

		//m_time.Initialize();

		return true;
	}
	void Engine::Run()
	{
		m_window->PollEvents();

		//m_time.Update();
		
		m_renderer->BeginFrame();
		m_renderer->EndFrame();
	}
	bool Engine::RequestClose() const noexcept
	{
		return m_window->ShouldClose();
	}
}