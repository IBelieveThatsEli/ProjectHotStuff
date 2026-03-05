#pragma once

#include "Graphics/RHI/Resources/Material.hpp"

namespace graphics::platform::opengl
{
	class Material final : public rhi::Material
	{
	public:
		~Material() override = default;
		
		rhi::Shader* GetShader() const override;
				
		void Bind() const override;
		void Unbind() const override;
	};
}