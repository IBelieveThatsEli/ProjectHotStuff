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
		m_vertexLayout = m_renderer->CreateVertexLayout();

		m_topology = desc.topology;

		if (!m_vertexLayout->Initialize())
		{
			std::fprintf(stderr, "Failed to initialize vertex input layout for mesh.\n");
			return false;
		}

		if (!m_vertexBuffer->Initialize({
			desc.vertexData.data(), 
			desc.vertexData.size() * sizeof(float),
			desc.layout.strideInBytes
		}))
		{
			std::fprintf(stderr, "Failed to initialize vertex buffer for mesh.\n");
			return false;
		}

		m_vertexBuffer->Bind();

		if (!desc.indexData.empty())
		{
			m_indexBuffer = m_renderer->CreateIndexBuffer();

			const size_t indexSize = (desc.indexType == IndexBuffer::Type::UInt16) ?
				sizeof(std::uint16_t) : 
				sizeof(std::uint32_t);

			m_indexBuffer->Initialize();

			if (!m_indexBuffer->LoadBuffers({
				desc.indexData.data(),
				desc.indexData.size() / indexSize,
				desc.indexType,
				false
			}))
			{
				std::fprintf(stderr, "Failed to load index buffer for mesh.\n");
				return false;
			}
		}

		if (!m_vertexLayout->LoadBuffers(desc.layout))
		{
			std::fprintf(stderr, "Failed to load vertex input layout for mesh.\n");
			return false;
		}

		m_vertexBuffer->Unbind();

		return true;
	}
	void Mesh::Draw() const
	{
		m_vertexLayout->Bind(); 
		//TODO
		m_indexBuffer->Bind();

		GLenum mode = GL_TRIANGLES;
		switch (m_topology)
		{
		case PrimitiveTopology::Triangles: mode = GL_TRIANGLES; break;
		case PrimitiveTopology::Lines:     mode = GL_LINES;     break;
		case PrimitiveTopology::Points:    mode = GL_POINTS;    break;
		}

		//TODO
		//glDrawArrays(mode, 0, static_cast<GLsizei>(m_vertexCount));
		glDrawElements(
			mode, 
			static_cast<GLsizei>(m_indexBuffer->GetCount()), 
			(m_indexBuffer->GetType() == IndexBuffer::Type::UInt16) ? GL_UNSIGNED_SHORT : GL_UNSIGNED_INT, 
			nullptr);

		m_vertexBuffer->Unbind();
	}
}