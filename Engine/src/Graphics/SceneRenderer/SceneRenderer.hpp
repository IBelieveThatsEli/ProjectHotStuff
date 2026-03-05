#pragma once

#include "Graphics/RHI/Managers/ResourceManager.hpp"

namespace scene
{
	class Scene;
}

namespace graphics
{
	class SceneRenderer
	{
	public:
		SceneRenderer(rhi::ResourceManager* resourceManager, rhi::Renderer* renderer);
		void Render(const scene::Scene* scene);
	private:
		rhi::ResourceManager* m_resourceManager = nullptr;
		rhi::Renderer* m_renderer = nullptr;
	};
}