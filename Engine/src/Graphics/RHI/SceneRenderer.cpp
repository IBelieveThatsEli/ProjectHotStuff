#include "SceneRenderer.hpp"

#include "Scene/Scene.hpp"
#include "Scene/Component/Mesh.hpp"

namespace graphics::rhi
{
	SceneRenderer::SceneRenderer(ResourceManager* resourceManager, Renderer* renderer)
		: m_resourceManager(resourceManager), m_renderer(renderer)
	{}
	void SceneRenderer::Render(const scene::Scene* scene)
	{
		auto& registry = scene->GetRegistry();
		registry.view<scene::component::Mesh>().each([&](auto entity, auto& meshRenderer)
		{
			auto mesh = m_resourceManager->GetMesh(meshRenderer.meshKey);
			auto material = m_resourceManager->GetMaterial(meshRenderer.materialKey);

			if (!mesh || !material)
				return;

			material->Bind();
			mesh->Draw();
		});
	}
}