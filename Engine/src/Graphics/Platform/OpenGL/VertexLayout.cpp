#include "VertexLayout.hpp"

#include <glad/gl.h>
#include <print>

namespace graphics::platform::opengl
{
	static void ToGLFormat(
		VertexLayout::AttributeFormat fmt,
		GLint& componentCount,
		GLenum& type)
	{
		switch (fmt)
		{
		case VertexLayout::AttributeFormat::F2:
			componentCount = 2; type = GL_FLOAT; break;
		case VertexLayout::AttributeFormat::F3:
			componentCount = 3; type = GL_FLOAT; break;
		case VertexLayout::AttributeFormat::F4:
			componentCount = 4; type = GL_FLOAT; break;
		default:
			componentCount = 0; type = GL_FLOAT; break;
		}
	}

	VertexLayout::~VertexLayout()
	{
		if (m_ID != 0)
		{
			glDeleteVertexArrays(1, &m_ID);
			m_ID = 0;
		}
	}

	bool VertexLayout::Initialize()
	{
		if (m_ID != 0)
		{
			std::fprintf(stderr, "VertexInputLayout already initialized.\n");
			return false;
		}

		glGenVertexArrays(1, &m_ID);
		if (m_ID == 0)
		{
			std::fprintf(stderr, "Failed to create VAO.\n");
			return false;
		}

		return true;
	}
	bool VertexLayout::LoadBuffers(const VertexLayout::Description& desc)
	{
		if (desc.strideInBytes == 0)
		{
			std::fprintf(stderr, "VertexInputLayout: stride cannot be zero.\n");
			return false;
		}

		if (m_ID == 0)
		{
			std::fprintf(stderr, "VAO hasnt been initialized.\n");
			return false;
		}

		glBindVertexArray(m_ID);

		for (const auto& attr : desc.attributes)
		{
			GLint components = 0;
			GLenum type = 0;
			ToGLFormat(attr.format, components, type);
			if (components == 0)
			{
				std::fprintf(stderr, "Invalid vertex attribute format.\n");
				continue;
			}

			glEnableVertexAttribArray(attr.location);
			glVertexAttribPointer(
				attr.location,
				components,
				type,
				GL_FALSE,
				static_cast<GLsizei>(desc.strideInBytes),
				reinterpret_cast<const void*>(static_cast<std::uintptr_t>(attr.offset))
			);
		}

		glBindVertexArray(0);
		return true;
	}

	void VertexLayout::Bind() const
	{
		glBindVertexArray(m_ID);
	}
	void VertexLayout::Unbind() const
	{
		glBindVertexArray(0);
	}
}