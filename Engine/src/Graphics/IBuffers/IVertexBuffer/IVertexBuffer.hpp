#pragma once

#include <cstdint>

namespace graphics
{
	struct VertexBufferDescription
	{
		const void* data = nullptr;        // Pointer to vertex data in CPU memory
		size_t sizeInBytes = 0;       // Total buffer size in bytes
		std::uint32_t strideInBytes = 0;   // Size of a single vertex in bytes
		bool dynamic = false;              // Hint: dynamic or static usage
	};

	class IVertexBuffer
	{
	public:
		virtual ~IVertexBuffer() = default;
		
		virtual bool Initialize(const VertexBufferDescription& desc) = 0;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;
	};
}