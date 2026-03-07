#pragma once

#include <memory>

#include "Platform/Window/Window.hpp"

namespace graphics::rhi
{
	class Mesh;
	class Shader;
	class VertexBuffer;
	class IndexBuffer;
	class VertexLayout;
	class Material;
	class Texture;
	class Pipeline;

	class Renderer
	{
	public:
		enum class API : std::uint8_t
		{
			OpenGL,
			Vulkan
		};

		virtual ~Renderer() = default;
		virtual bool Initialize(::platform::Window* window) = 0;
		virtual void BeginFrame() = 0;
		virtual void EndFrame() = 0;

		virtual std::unique_ptr<Mesh> CreateMesh() = 0;
		virtual std::unique_ptr<Shader> CreateShader() = 0;
		virtual std::unique_ptr<VertexBuffer> CreateVertexBuffer() = 0;
		virtual std::unique_ptr<IndexBuffer> CreateIndexBuffer() = 0;
		virtual std::unique_ptr<VertexLayout> CreateVertexLayout() = 0;
		virtual std::unique_ptr<Material> CreateMaterial() = 0;
		virtual std::unique_ptr<Texture> CreateTexture() = 0;
		virtual std::unique_ptr<Pipeline> CreatePipeline() = 0;

		static std::unique_ptr<Renderer> CreateRenderer(API api = API::OpenGL);

	protected:
		::platform::Window* m_window{ nullptr };
	};
}