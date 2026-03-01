#pragma once

#include "Graphics/IShader/IShader.hpp"

namespace graphics::opengl
{
	class Shader final : public IShader
	{
	public:
		Shader() = default;
		~Shader() override;
		
		bool Initialize(const ShaderPipelineDescription& desc) override;
		
		void Bind() const override;
		void Unbind() const override;
	private:
		uint32_t m_ID = 0;
	};
}