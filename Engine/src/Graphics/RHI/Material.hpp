#pragma once

#include "Graphics/IShader/IShader.hpp"
#include "Graphics/ITexture/ITexture.hpp"

namespace graphics::rhi
{
	class Material
	{
	public:
		virtual ~Material() = default;

		virtual Shader* GetShader() const = 0;

		virtual void SetBaseColor(float r, float g, float b, float a) = 0;

		virtual void SetBaseColorTexture(Texture* texture) = 0;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;
	};
}