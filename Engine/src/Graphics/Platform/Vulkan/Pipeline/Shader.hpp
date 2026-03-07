#pragma once

#include "Graphics/RHI/Pipeline/Shader.hpp"

#include <volk.h>
#include <vector>

namespace graphics::platform::vulkan
{
	class Shader final : public rhi::Shader
	{
	public:
		explicit Shader(VkDevice device);
		~Shader() override;

		bool Initialize(const rhi::ShaderPipelineDescription& desc) override;

		void Bind() const override;
		void Unbind() const override;

		void SetInt(std::string_view path, std::int32_t value) const override;
		void SetFloat(std::string_view path, float value) const override;
		void SetBool(std::string_view path, bool value) const override;
		void SetVec(std::string_view path, std::span<const float> value) const override;
		void SetMat(
			std::string_view path,
			std::span<const float> value,
			std::uint32_t rows,
			std::uint32_t cols,
			bool transpose = false) const override;

		[[nodiscard]] const std::vector<VkPipelineShaderStageCreateInfo>& GetStageCreateInfos() const;
	private:
		VkDevice m_device{ VK_NULL_HANDLE };

		std::vector<VkShaderModule> m_modules;
		std::vector<VkPipelineShaderStageCreateInfo> m_stageCreateInfos;

		static VkShaderStageFlagBits ToVkStage(rhi::ShaderStage stage);
	};
}