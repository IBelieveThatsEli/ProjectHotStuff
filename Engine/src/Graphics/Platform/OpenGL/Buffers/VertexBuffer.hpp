#pragma once

#include "Graphics/RHI/Buffers/VertexBuffer.hpp"

namespace graphics::platform::opengl
{
	class VertexBuffer final : public rhi::VertexBuffer
	{
	public:
		~VertexBuffer() override;
		
		bool Initialize(const Description& desc) override;
		void Bind() const override;
		void Unbind() const override;
	private:
		std::uint32_t m_ID = 0;
	};
}