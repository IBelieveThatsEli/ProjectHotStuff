#include "VertexInputLayout.hpp"

#include <glad/glad.h>

namespace graphics::opengl
{
    static void ToGLFormat(
        graphics::VertexAttributeFormat fmt,
        GLint& componentCount,
        GLenum& type)
    {
        switch (fmt)
        {
        case graphics::VertexAttributeFormat::F2:
            componentCount = 2; type = GL_FLOAT; break;
        case graphics::VertexAttributeFormat::F3:
            componentCount = 3; type = GL_FLOAT; break;
        case graphics::VertexAttributeFormat::F4:
            componentCount = 4; type = GL_FLOAT; break;
        default:
            componentCount = 0; type = GL_FLOAT; break;
        }
    }
	VertexInputLayout::~VertexInputLayout()
	{
		if (m_ID != 0)
		{
			glDeleteVertexArrays(1, &m_ID);
			m_ID = 0;
		}
	}
	bool VertexInputLayout::Initialize(const VertexInputLayoutDescription& desc)
	{
        if (m_ID != 0)
        {
            std::fprintf(stderr, "VertexInputLayout already initialized.\n");
            return false;
        }

        if (desc.strideInBytes == 0)
        {
            std::fprintf(stderr, "VertexInputLayout: stride cannot be zero.\n");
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
    bool VertexInputLayout::LoadBuffers(const VertexInputLayoutDescription& desc)
    {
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
	void VertexInputLayout::Bind() const
	{
		glBindVertexArray(m_ID);
	}
	void VertexInputLayout::Unbind() const
	{
        glBindVertexArray(0);
	}
}