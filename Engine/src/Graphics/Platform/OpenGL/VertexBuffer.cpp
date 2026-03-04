#include "VertexBuffer.hpp"

#include <glad/gl.h>
#include <print>

namespace graphics::platform::opengl
{
	VertexBuffer::~VertexBuffer()
	{
		if (m_ID != 0)
		{
			glDeleteBuffers(1, &m_ID);
		}
	}
	bool VertexBuffer::Initialize(const VertexBuffer::Description& desc)
	{
		if (m_ID != 0)
		{
			std::fprintf(stderr, "Vertex buffer is already initialized.\n");
			return false;
		}

		glGenBuffers(1, &m_ID);

		if (m_ID == 0)
		{
			std::fprintf(stderr, "Failed to create OpenGL vertex buffer.\n");
			return false;
		}

		if (desc.data == nullptr || desc.sizeInBytes == 0)
		{
			std::fprintf(stderr, "Invalid vertex buffer description: data pointer is null or size is zero.\n");
			glDeleteBuffers(1, &m_ID);
			m_ID = 0;
			return false;
		}

		glBindBuffer(GL_ARRAY_BUFFER, m_ID);
		glBufferData(GL_ARRAY_BUFFER, desc.sizeInBytes, desc.data, desc.dynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		return true;
	}
	void VertexBuffer::Bind() const
	{
		glBindBuffer(GL_ARRAY_BUFFER, m_ID);
	}
	void VertexBuffer::Unbind() const
	{
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}
}