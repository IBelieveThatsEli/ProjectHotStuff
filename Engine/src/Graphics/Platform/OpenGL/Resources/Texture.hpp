#pragma once

#include "Graphics/RHI/Resources/Texture.hpp"

namespace graphics::platform::opengl
{
	class Texture final : public rhi::Texture
	{
	public:
		Texture() = default;
		~Texture() override;
		bool Initialize(const Description& desc) override;
		void Bind(std::uint32_t slot = 0) const override;
		void Unbind(std::uint32_t slot = 0) const override;
	private:
		std::uint32_t m_ID = 0;
	};
}