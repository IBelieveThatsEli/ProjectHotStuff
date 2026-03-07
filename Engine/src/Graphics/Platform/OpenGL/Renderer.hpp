#pragma once

#include "Graphics/RHI/Renderer.hpp"

namespace graphics::platform::opengl
{
	class Renderer final : public rhi::Renderer
	{
	public:
		~Renderer() override;
		
		bool Initialize(::platform::Window* window) override;
		
		void BeginFrame() override;
		void EndFrame() override;

		std::unique_ptr<rhi::Mesh> CreateMesh() override;
		std::unique_ptr<rhi::Shader> CreateShader() override;
		std::unique_ptr<rhi::VertexBuffer> CreateVertexBuffer() override;
		std::unique_ptr<rhi::IndexBuffer> CreateIndexBuffer() override;
		std::unique_ptr<rhi::VertexLayout> CreateVertexLayout() override;
		std::unique_ptr<rhi::Material> CreateMaterial() override;
		std::unique_ptr<rhi::Texture> CreateTexture() override;
		std::unique_ptr<rhi::Pipeline> CreatePipeline() override;
	};
}