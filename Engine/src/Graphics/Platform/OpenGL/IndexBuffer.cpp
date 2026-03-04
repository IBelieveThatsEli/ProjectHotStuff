#include "IndexBuffer.hpp"

#include <glad/gl.h>
#include <print>

namespace graphics::platform::opengl
{
	IndexBuffer::~IndexBuffer()
	{
		if (m_ID != 0)
		{
			glDeleteBuffers(1, &m_ID);
		}
	}
	bool IndexBuffer::Initialize()
	{
		if (m_ID != 0)
		{
			std::fprintf(stderr, "Index buffer is already initialized.\n");
			return false;
		}

		glGenBuffers(1, &m_ID);
		if (m_ID == 0)
		{
			std::fprintf(stderr, "Failed to create OpenGL index buffer.\n");
			return false;
		}

		return true;
	}
	bool IndexBuffer::LoadBuffers(const Description& desc)
	{
		if (m_ID == 0)
		{
			std::fprintf(stderr, "Index buffer must be initialized before loading data.\n");
			return false;
		}

		if (desc.data == nullptr || desc.indexCount == 0)
		{
			std::fprintf(stderr, "Invalid index buffer description: data pointer is null or index count is zero.\n");
			return false;
		}

		m_indexCount = desc.indexCount;
		m_type = desc.indexType;

		GLenum glIndexType = GL_UNSIGNED_INT;
		switch (desc.indexType)
		{
		case Type::UInt16: glIndexType = GL_UNSIGNED_SHORT; break;
		case Type::UInt32: glIndexType = GL_UNSIGNED_INT; break;
		};

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
		glBufferData(
			GL_ELEMENT_ARRAY_BUFFER, 
			desc.indexCount * (glIndexType == GL_UNSIGNED_SHORT ? sizeof(std::uint16_t) : sizeof(std::uint32_t)), 
			desc.data, 
			desc.dynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);

		return true;
	}
	void IndexBuffer::Bind() const
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
	}
	void IndexBuffer::Unbind() const
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}
}