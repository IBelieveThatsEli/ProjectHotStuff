#include "Application.hpp"
#include "Engine/Engine.hpp"
#include <print>
using namespace std;

namespace application
{
	bool Initialize()
	{
		return Engine::Get().Initialize(graphics::rhi::Renderer::API::Vulkan);
	}

	void Run()
	{
		auto& engine = Engine::Get();

		while (!engine.RequestClose())
		{
			engine.Run();
		}
	}
}