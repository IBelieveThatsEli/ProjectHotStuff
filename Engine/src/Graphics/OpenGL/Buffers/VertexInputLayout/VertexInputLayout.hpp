#pragma once

#include "Graphics/IBuffers/IVertexInputLayout/IVertexInputLayout.hpp"
#include "Graphics/OpenGL/Buffers/VertexBuffer/VertexBuffer.hpp"

namespace graphics::opengl
{
	class VertexInputLayout final : public IVertexInputLayout
	{
	public:
		VertexInputLayout() = default;
		~VertexInputLayout() override;

		bool Initialize(const VertexInputLayoutDescription& desc) override;
		bool LoadBuffers(const const VertexInputLayoutDescription& desc);

		void Bind() const override;
		void Unbind() const override;
	private:
		std::uint32_t m_ID = 0;
	};
}