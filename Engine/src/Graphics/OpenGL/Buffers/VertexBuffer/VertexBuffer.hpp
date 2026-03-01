#pragma once

#include "Graphics/IBuffers/IVertexBuffer/IVertexBuffer.hpp"

#include <cstdint>

namespace graphics::opengl
{
	class VertexBuffer final : public IVertexBuffer
	{
	public:
		~VertexBuffer() override;

		bool Initialize(const VertexBufferDescription& desc) override;

		void Bind() const override;
		void Unbind() const override;
	private:
		uint32_t m_ID = 0;
	};
}