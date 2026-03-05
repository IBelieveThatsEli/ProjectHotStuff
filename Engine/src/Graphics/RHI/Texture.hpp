#pragma once

#include <cstdint>

namespace graphics::rhi
{
	class Texture
	{
	public:
		enum class Format : std::uint8_t
		{
			RGBA8,
		};

		struct Description
		{
			const void* data = nullptr;    // Pointer to texture data in CPU memory
			std::int32_t width = 0;        // Texture width in pixels
			std::int32_t height = 0;       // Texture height in pixels
			Format format = Format::RGBA8; // Texture format
		};

		virtual ~Texture() = default;

		virtual bool Initialize(const Description& desc) = 0;

		virtual void Bind(std::uint32_t slot = 0) const = 0;
		virtual void Unbind(std::uint32_t slot = 0) const = 0;
	};
}