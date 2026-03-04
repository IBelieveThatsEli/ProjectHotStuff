#pragma once

#include "Graphics/RHI/Mesh.hpp"

namespace graphics::platform::opengl
{
	class VertexBuffer;
	class IndexBuffer;
	class VertexLayout;

	class Mesh final : public rhi::Mesh
	{
	public:
		Mesh(rhi::Renderer* renderer);
		~Mesh() override = default;
		
		bool Initialize(const Description& desc) override;
		
		void Draw() const override;
	};
}