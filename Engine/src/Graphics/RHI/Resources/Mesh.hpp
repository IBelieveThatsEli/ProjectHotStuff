#pragma once

#include <span>
#include <cstddef>
#include <cstdint>
#include <memory>

#include "Graphics/RHI/Buffers/VertexBuffer.hpp"
#include "Graphics/RHI/Buffers/IndexBuffer.hpp"
#include "Graphics/RHI/Pipeline/VertexLayout.hpp"

namespace graphics::rhi
{
	class Renderer;

	class Mesh
	{
	public:
		enum class PrimitiveTopology : std::uint8_t
		{
			Triangles,
			Lines,
			Points
		};

		struct Description
		{
			std::span<const std::byte> vertexData;
			size_t vertexCount = 0;
			std::span<const std::byte> indexData;
			VertexLayout::Description layout;
			IndexBuffer::Type indexType = IndexBuffer::Type::UInt16;
			PrimitiveTopology topology = PrimitiveTopology::Triangles;
		};

		virtual ~Mesh() = default;

		virtual bool Initialize(Renderer* renderer, const Description& desc) = 0;

		virtual void Draw() const = 0;

	protected:
		std::unique_ptr<VertexBuffer> m_vertexBuffer{ nullptr };
		std::unique_ptr<IndexBuffer>  m_indexBuffer { nullptr };
		std::unique_ptr<VertexLayout> m_vertexLayout{ nullptr };
		size_t m_vertexCount = 0;
		PrimitiveTopology m_topology = PrimitiveTopology::Triangles;
	};
}