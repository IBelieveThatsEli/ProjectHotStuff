#include "Shader.hpp"

#include <print>

namespace graphics::platform::vulkan
{
	Shader::Shader(VkDevice device)
		: m_device(device)
	{}
	Shader::~Shader()
	{
		for (auto module : m_modules)
			vkDestroyShaderModule(m_device, module, nullptr);
	}
	bool Shader::Initialize(const rhi::ShaderPipelineDescription& desc)
	{
		for (const auto& moduleDesc : desc.shaderModules)
		{
			VkShaderModuleCreateInfo createInfo{};
			createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
			createInfo.codeSize = moduleDesc.bytecode.size();
			createInfo.pCode = reinterpret_cast<const uint32_t*>(moduleDesc.bytecode.data());

			VkShaderModule module{ VK_NULL_HANDLE };
			if (vkCreateShaderModule(m_device, &createInfo, nullptr, &module) != VK_SUCCESS)
			{
				std::fprintf(stderr, "Failed to create shader module\n");
				return false;
			}

			m_modules.emplace_back(module);

			VkPipelineShaderStageCreateInfo stageInfo{};
			stageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
			stageInfo.stage = ToVkStage(moduleDesc.stage);
			stageInfo.module = module;
			stageInfo.pName = "main";

			m_stageCreateInfos.emplace_back(stageInfo);
		}
		
		return true;
	}
	void Shader::Bind() const
	{

	}
	void Shader::Unbind() const
	{

	}
	void Shader::SetInt(std::string_view path, std::int32_t value) const
	{

	}
	void Shader::SetFloat(std::string_view path, float value) const
	{

	}
	void Shader::SetBool(std::string_view path, bool value) const
	{

	}
	void Shader::SetVec(std::string_view path, std::span<const float> value) const
	{

	}
	void Shader::SetMat(
		std::string_view path,
		std::span<const float> value,
		std::uint32_t rows,
		std::uint32_t cols,
		bool transpose) const 
	{

	}
	const std::vector<VkPipelineShaderStageCreateInfo>& Shader::GetStageCreateInfos() const
	{
		return m_stageCreateInfos;
	}
	VkShaderStageFlagBits Shader::ToVkStage(rhi::ShaderStage stage)
	{
		switch (stage)
		{
		case rhi::ShaderStage::Vertex:   return VK_SHADER_STAGE_VERTEX_BIT;
		case rhi::ShaderStage::Fragment: return VK_SHADER_STAGE_FRAGMENT_BIT;
		case rhi::ShaderStage::Compute:  return VK_SHADER_STAGE_COMPUTE_BIT;
		default:                         return VK_SHADER_STAGE_VERTEX_BIT;
		}
	}
}