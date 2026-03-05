#pragma once

#include <cstdint>
#include <vector>
#include <memory>

namespace graphics::rhi
{
	class VertexLayout
	{
	public:
		enum class AttributeFormat
		{
			F2, // Float2
			F3,
			F4
		};

		struct AttributeDesc
		{
			std::uint32_t location;
			AttributeFormat format;
			std::uint32_t offset;
		};

		struct Description
		{
			std::vector<AttributeDesc> attributes;
			std::uint32_t strideInBytes = 0;
		};

		virtual ~VertexLayout() = default;
		
		virtual bool Initialize() = 0;
		virtual bool LoadBuffers(const Description& desc) = 0;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;
	};
}