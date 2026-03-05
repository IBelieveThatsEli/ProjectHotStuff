#include "Material.hpp"

#include "Graphics/Platform/OpenGL/Pipeline/Shader.hpp"
//#include "Texture.hpp"
#include "Graphics/RHI/Resources/Texture.hpp"

namespace graphics::platform::opengl
{
	rhi::Shader* Material::GetShader() const
	{
		return m_shader;
	}
	void Material::Bind() const
	{
		if (!m_shader)
			return;
		
		m_shader->Bind();
		m_shader->SetBool("gMaterial_useBaseColorTex", false);

		if (m_baseColorTexture)
		{
			m_shader->SetBool("gMaterial_useBaseColorTex", true);
			m_baseColorTexture->Bind(0);
		}

		m_shader->SetVec("gMaterial_baseColor", m_baseColor);
	}
	void Material::Unbind() const
	{
		if (m_shader)
			m_shader->Unbind();
		
		if (m_baseColorTexture)
			m_baseColorTexture->Unbind(0);
	}
}