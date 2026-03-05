#include "SceneRenderer.hpp"

#include "Scene/Scene.hpp"
#include "Scene/Component/Mesh.hpp"
#include "Scene/Component/Transform.hpp"

#include <glm/mat4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace graphics
{
	SceneRenderer::SceneRenderer(rhi::ResourceManager* resourceManager, rhi::Renderer* renderer)
		: m_resourceManager(resourceManager), m_renderer(renderer)
	{
	}
	void SceneRenderer::Render(const scene::Scene* scene)
	{
		glm::mat4 view = glm::mat4(1.0f);
		view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
		glm::mat4 projection = glm::mat4(1.0f);
		projection = glm::perspective(glm::radians(45.0f), 16.f / 9.f, 0.1f, 100.0f);

		auto& registry = scene->GetRegistry();
		registry.view<const scene::component::Mesh, const scene::component::Transform>()
			.each([&](auto entity, auto& meshRenderer, auto& transform)
				{
					auto mesh = m_resourceManager->GetMesh(meshRenderer.meshKey);
					auto material = m_resourceManager->GetMaterial(meshRenderer.materialKey);

					if (!mesh || !material)
						return;

					material->Bind();

					if (auto* shader = material->GetShader())
					{
						shader->SetMat("view", { glm::value_ptr(view), 16 }, 4, 4);
						shader->SetMat("projection", { glm::value_ptr(projection), 16 }, 4, 4);
						shader->SetMat("model", { glm::value_ptr(transform.GetModelMatrix()), 16 }, 4, 4);
					}

					mesh->Draw();
				}
			);
	}
}