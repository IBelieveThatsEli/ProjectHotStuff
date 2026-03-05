#pragma once

#include <cstdint>
#include <memory>

namespace graphics::rhi
{
	class VertexBuffer
	{
	public:
		struct Description
		{
			const void* data = nullptr;     // Pointer to vertex data in CPU memory
			size_t sizeInBytes = 0;			// Total buffer size in bytes
			std::uint32_t strideInBytes = 0;// Size of a single vertex in bytes
			bool dynamic = false;           // Hint: dynamic or static usage
		};

		virtual ~VertexBuffer() = default;
		
		virtual bool Initialize(const Description& desc) = 0;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;
	};
}