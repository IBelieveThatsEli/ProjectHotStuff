#include "Texture.hpp"

#include <glad/gl.h>

namespace graphics::platform::opengl
{
	Texture::~Texture()
	{
		if (m_ID != 0)
		{
			glDeleteTextures(1, &m_ID);
			m_ID = 0;
		}
	}
	bool Texture::Initialize(const Description& desc)
	{
		glGenTextures(1, &m_ID);
		glBindTexture(GL_TEXTURE_2D, m_ID);
		
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		
		// TODO: Support more formats
		GLenum internalFormat = GL_RGBA8;
		GLenum dataFormat = GL_RGBA;
		
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, desc.width, desc.height, 0, dataFormat, GL_UNSIGNED_BYTE, desc.data);
		glGenerateMipmap(GL_TEXTURE_2D);
		
		return true;
	}
	void Texture::Bind(std::uint32_t slot) const
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, m_ID);
	}
	void Texture::Unbind(std::uint32_t slot) const
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, 0);
	}
}