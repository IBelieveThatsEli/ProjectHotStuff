#include "Engine.hpp"

#include "Platform/Window/Window.hpp"

#include <print>
using namespace std;
namespace gr = graphics::rhi;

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
	}
	Engine::~Engine()
	{
		if (m_window)
		{
			m_window.reset();
		}
	}
	bool Engine::Initialize(gr::Renderer::API api)
	{
		if (!m_window->Initialize(api == gr::Renderer::API::Vulkan))
			return false;

		m_renderer = gr::Renderer::CreateRenderer(api);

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