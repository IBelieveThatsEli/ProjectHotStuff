#pragma once

#include "Graphics/RHI/Pipeline/VertexLayout.hpp"

namespace graphics::platform::opengl
{
	class VertexLayout final : public rhi::VertexLayout
	{
	public:
		~VertexLayout() override;

		bool Initialize() override;
		bool LoadBuffers(const Description& desc) override;
		
		void Bind() const override;
		void Unbind() const override;
	private:
		std::uint32_t m_ID = 0;
	};
}