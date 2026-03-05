#pragma once

#include "Managers/ResourceManager.hpp"

namespace scene
{
	class Scene;
}

namespace graphics::rhi
{
	class SceneRenderer
	{
	public:
		SceneRenderer(ResourceManager* resourceManager, Renderer* renderer);
		void Render(const scene::Scene* scene);
	private:
		ResourceManager* m_resourceManager = nullptr;
		Renderer* m_renderer = nullptr;
	};
}