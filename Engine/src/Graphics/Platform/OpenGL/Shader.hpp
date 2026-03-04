#pragma once

#include "Graphics/RHI/Shader.hpp"

namespace graphics::platform::opengl
{
	class Shader final : public rhi::Shader
	{
	public:
		Shader() = default;
		~Shader() override;
		
		bool Initialize(const rhi::ShaderPipelineDescription& desc) override;
		
		void Bind() const override;
		void Unbind() const override;
	private:
		uint32_t m_ID = 0;
	};
}