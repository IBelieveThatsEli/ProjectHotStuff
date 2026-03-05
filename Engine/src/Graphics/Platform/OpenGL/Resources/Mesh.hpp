#pragma once

#include "Graphics/RHI/resources/Mesh.hpp"

namespace graphics::platform::opengl
{
	class VertexBuffer;
	class IndexBuffer;
	class VertexLayout;

	class Mesh final : public rhi::Mesh
	{
	public:
		~Mesh() override = default;
		
		bool Initialize(rhi::Renderer* renderer, const Description& desc) override;
		
		void Draw() const override;
	};
}