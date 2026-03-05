#include "Scene.hpp"

namespace scene
{
	entt::entity Scene::CreateEntity()
	{
		return m_registry.create();
	}
	void Scene::DestroyEntity(entt::entity entity)
	{
		m_registry.destroy(entity);
	}
}