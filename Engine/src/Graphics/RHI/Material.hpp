#pragma once

namespace graphics::rhi
{
	class Texture;
	class Shader;

	class Material
	{
	public:
		virtual ~Material() = default;

		void LoadShader(Shader* shader)
		{
			m_shader = shader;
		}

		virtual Shader* GetShader() const = 0;

		void SetBaseColor(float r, float g, float b, float a)
		{
			m_baseColor[0] = r;
			m_baseColor[1] = g;
			m_baseColor[2] = b;
			m_baseColor[3] = a;
		}

		void SetBaseColorTexture(Texture* texture)
		{
			m_baseColorTexture = texture;
		}

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

	protected:
		Shader* m_shader = nullptr;
		Texture* m_baseColorTexture = nullptr;

		float m_baseColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	};
}