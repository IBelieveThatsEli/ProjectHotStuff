#pragma once

#include <span>
#include <cstddef>
#include <cstdint>
#include <memory>

#include "Renderer.hpp"

namespace graphics::rhi
{
	class VertexBuffer;
	class IndexBuffer;
	class VertexLayout;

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
			std::span<const std::byte> indexData;
			size_t vertexStride = 0;
			PrimitiveTopology topology = PrimitiveTopology::Triangles;
		};

		explicit Mesh(Renderer* renderer) : m_renderer(renderer) {}
		virtual ~Mesh() = default;

		virtual bool Initialize(const Description& desc) = 0;

		virtual void Draw() const = 0;

	protected:
		Renderer* m_renderer{ nullptr };
		std::unique_ptr<VertexBuffer> m_vertexBuffer{ nullptr };
		std::unique_ptr<IndexBuffer> m_indexBuffer{ nullptr };
		std::unique_ptr<VertexLayout> m_vertexLayout{ nullptr };
		PrimitiveTopology m_topology = PrimitiveTopology::Triangles;
	};
}