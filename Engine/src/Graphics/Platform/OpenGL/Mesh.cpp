#include "Mesh.hpp"

#include <glad/gl.h>
#include <print>

#include "VertexLayout.hpp"
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"
#include "Renderer.hpp"

namespace graphics::platform::opengl
{
	Mesh::Mesh(rhi::Renderer* renderer)
		: rhi::Mesh(renderer)
	{}
	bool Mesh::Initialize(const Description& desc)
	{
		m_vertexBuffer = m_renderer->CreateVertexBuffer();
		m_indexBuffer = m_renderer->CreateIndexBuffer();
		m_vertexLayout = m_renderer->CreateVertexLayout();

		m_topology = desc.topology;

		VertexLayout::Description layoutDesc{
			{
				{ 0, VertexLayout::AttributeFormat::F3, 0 }  // vec3 at location 0
			},
			static_cast<std::uint32_t>(desc.vertexStride)
		};

		m_vertexLayout->Initialize();

		VertexBuffer::Description vertexBufferDesc{
			desc.vertexData.data(),
			desc.vertexData.size(),
			false
		};

		if (desc.indexData.size() > 0)
		{
			m_indexBuffer->Initialize();
		}

		if (!m_vertexBuffer->Initialize(vertexBufferDesc))
		{
			std::fprintf(stderr, "Failed to initialize vertex buffer for mesh.\n");
			return false;
		}

		m_vertexBuffer->Bind();

		IndexBuffer::Description indexBufferDesc{
			desc.indexData.data(),
			desc.indexData.size() / ((desc.vertexStride == 3 * sizeof(float)) ? sizeof(std::uint16_t) : sizeof(std::uint32_t)),
			(desc.vertexStride == 3 * sizeof(float)) ? IndexBuffer::Type::UInt16 : IndexBuffer::Type::UInt32,
			false
		};

		if (!m_indexBuffer->LoadBuffers(indexBufferDesc))
		{
			std::fprintf(stderr, "Failed to load index buffer for mesh.\n");
			return false;
		}

		if (!m_vertexLayout->LoadBuffers(layoutDesc))
		{
			std::fprintf(stderr, "Failed to load vertex input layout for mesh.\n");
			return false;
		}

		m_vertexBuffer->Unbind();

		//m_vertexCount = desc.vertexData.size() / desc.vertexStride;

		return true;
	}
	void Mesh::Draw() const
	{
		m_vertexLayout->Bind();
		m_indexBuffer->Bind();

		GLenum mode = GL_TRIANGLES;
		switch (m_topology)
		{
		case PrimitiveTopology::Triangles: mode = GL_TRIANGLES; break;
		case PrimitiveTopology::Lines:     mode = GL_LINES;     break;
		}

		//glDrawArrays(mode, 0, static_cast<GLsizei>(m_vertexCount));
		glDrawElements(
			mode, 
			static_cast<GLsizei>(m_indexBuffer->GetCount()), 
			(m_indexBuffer->GetType() == IndexBuffer::Type::UInt16) ? GL_UNSIGNED_SHORT : GL_UNSIGNED_INT, 
			nullptr);

		m_vertexBuffer->Unbind();
	}
}