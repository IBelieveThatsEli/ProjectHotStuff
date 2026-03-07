#include "ResourceManager.hpp"

namespace graphics::rhi
{
	ResourceManager::ResourceManager(Renderer* renderer)
		: m_renderer(renderer)
	{}
	std::shared_ptr<Mesh> ResourceManager::LoadMesh(std::string_view key, const Mesh::Description& desc)
	{
		if (auto it = m_meshCache.Get(key))
			return it;

		auto mesh = m_renderer->CreateMesh();
		if (!mesh->Initialize(m_renderer, desc))
		{
			std::fprintf(stderr, "Failed to initialize mesh resource: %s\n", key.data());
			return nullptr;
		}

		auto handle = std::shared_ptr<Mesh>(std::move(mesh));
		m_meshCache.Add(key, handle);
		return handle;
	}
	std::shared_ptr<Mesh> ResourceManager::GetMesh(std::string_view key) const
	{
		return m_meshCache.Get(key);
	}

	std::shared_ptr<Shader> ResourceManager::LoadShader(std::string_view key, const ShaderPipelineDescription& desc)
	{
		if (auto it = m_shaderCache.Get(key))
			return it;

		auto shader = m_renderer->CreateShader();
		if (!shader->Initialize(desc))
		{
			std::fprintf(stderr, "Failed to initialize shader resource: %s\n", key.data());
			return nullptr;
		}

		auto handle = std::shared_ptr<Shader>(std::move(shader));
		m_shaderCache.Add(key, handle);
		return handle;
	}
	std::shared_ptr<Shader> ResourceManager::GetShader(std::string_view key) const
	{
		return m_shaderCache.Get(key);
	}

	std::shared_ptr<Material> ResourceManager::LoadMaterial(std::string_view key, Shader* shader)
	{
		if (auto it = m_materialCache.Get(key))
			return it;

		auto material = m_renderer->CreateMaterial();
		material->LoadShader(shader);
		
		auto handle = std::shared_ptr<Material>(std::move(material));
		m_materialCache.Add(key, handle);
		return handle;
	}
	std::shared_ptr<Material> ResourceManager::GetMaterial(std::string_view key) const
	{
		return m_materialCache.Get(key);
	}

	std::shared_ptr<Texture> ResourceManager::LoadTexture(std::string_view key, const Texture::Description& desc)
	{
		if (auto it = m_textureCache.Get(key))
			return it;

		auto texture = m_renderer->CreateTexture();
		if (!texture->Initialize(desc))
		{
			std::fprintf(stderr, "Failed to initialize texture resource: %s\n", key.data());
			return nullptr;
		}

		auto handle = std::shared_ptr<Texture>(std::move(texture));
		m_textureCache.Add(key, handle);
		return handle;
	}
	std::shared_ptr<Texture> ResourceManager::GetTexture(std::string_view key) const
	{
		return m_textureCache.Get(key);
	}
	std::shared_ptr<Pipeline> ResourceManager::LoadPipeline(std::string_view key, const Pipeline::Description& desc)
	{
		if (auto it = m_pipelineCache.Get(key))
			return it;

		auto pipeline = m_renderer->CreatePipeline();
		if (!pipeline->Initialize(desc))
		{
			std::fprintf(stderr, "Failed to initialize pipeline resource: %s\n", key.data());
			return nullptr;
		}

		auto handle = std::shared_ptr<Pipeline>(std::move(pipeline));
		m_pipelineCache.Add(key, handle);
		return handle;
	}
	std::shared_ptr<Pipeline> ResourceManager::GetPipeline(std::string_view key) const
	{
		return m_pipelineCache.Get(key);
	}
	void ResourceManager::UnloadAll()
	{
		m_meshCache.UnloadAll();
		m_pipelineCache.UnloadAll();
		m_shaderCache.UnloadAll();
		m_materialCache.UnloadAll();
		m_textureCache.UnloadAll();
	}
}