#pragma once

#include <string>
#include <string_view>
#include <unordered_map>
#include <memory>

#include "ResourceCache.hpp"

#include "Graphics/RHI/Renderer.hpp"
#include "Graphics/RHI/Pipeline/Pipeline.hpp"
#include "Graphics/RHI/Pipeline/Shader.hpp"
#include "Graphics/RHI/Resources/Mesh.hpp"
#include "Graphics/RHI/Resources/Material.hpp"
#include "Graphics/RHI/Resources/Texture.hpp"

namespace graphics::rhi
{
	class ResourceManager
	{
	public:
		explicit ResourceManager(Renderer* renderer);

		std::shared_ptr<Mesh> LoadMesh(std::string_view key, const Mesh::Description& desc);
		std::shared_ptr<Mesh> GetMesh(std::string_view key) const;

		std::shared_ptr<Shader> LoadShader(std::string_view key, const ShaderPipelineDescription& desc);
		std::shared_ptr<Shader> GetShader(std::string_view key) const;

		std::shared_ptr<Material> LoadMaterial(std::string_view key, Shader* shader);
		std::shared_ptr<Material> GetMaterial(std::string_view key) const;

		std::shared_ptr<Texture> LoadTexture(std::string_view key, const Texture::Description& desc);
		std::shared_ptr<Texture> GetTexture(std::string_view key) const;

		std::shared_ptr<Pipeline> LoadPipeline(std::string_view key, const Pipeline::Description& desc);
		std::shared_ptr<Pipeline> GetPipeline(std::string_view key) const;

		void UnloadAll();
	private:
		Renderer* m_renderer = nullptr;

		ResourceCache<Mesh> m_meshCache;
		ResourceCache<Shader> m_shaderCache;
		ResourceCache<Material> m_materialCache;
		ResourceCache<Texture> m_textureCache;
		ResourceCache<Pipeline> m_pipelineCache;
	};
}