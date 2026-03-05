#pragma once

#include "Graphics/RHI/Buffers/IndexBuffer.hpp"

namespace graphics::platform::opengl
{
	class IndexBuffer final : public rhi::IndexBuffer
	{
	public:
		~IndexBuffer() override;
		
		bool Initialize() override;
		bool LoadBuffers(const Description& desc) override;
		void Bind() const override;
		void Unbind() const override;

	private:
		std::uint32_t m_ID = 0;
	};
}