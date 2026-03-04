#pragma once

#include <cstdint>
#include <memory>

namespace graphics::rhi
{
	class IndexBuffer
	{
	public:
		enum class Type : std::uint8_t
		{
			UInt16,
			UInt32
		};

		struct Description
		{
			const void* data = nullptr;
			size_t indexCount = 0;
			Type indexType = Type::UInt32;
			bool dynamic = false;
		};

		virtual ~IndexBuffer() = default;
		virtual bool Initialize() = 0;
		virtual bool LoadBuffers(const Description& desc) = 0;
		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		size_t GetCount() const
		{
			return m_indexCount;
		}
		Type GetType() const
		{
			return m_type;
		}
	protected:
		size_t m_indexCount = 0;
		Type m_type = Type::UInt32;
	};
}