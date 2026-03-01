#pragma once

#include <cstdint>
#include <vector>

namespace graphics
{
	enum class VertexAttributeFormat
	{
		F2, F3, F4
	};

	struct VertexAttributeDesc
	{
		std::uint32_t location;
		VertexAttributeFormat format;
		std::uint32_t offset;
	};

	struct VertexInputLayoutDescription
	{
		std::vector<VertexAttributeDesc> attributes;
		std::uint32_t strideInBytes = 0;
	};

	class IVertexInputLayout
	{
	public:
		virtual ~IVertexInputLayout() = default;
		
		virtual bool Initialize(const VertexInputLayoutDescription& desc) = 0;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;
	};
}