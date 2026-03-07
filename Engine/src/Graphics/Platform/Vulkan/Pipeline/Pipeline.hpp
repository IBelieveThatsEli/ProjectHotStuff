#pragma once

#include "Graphics/RHI/Pipeline/Pipeline.hpp"

#include <volk.h>

namespace graphics::platform::vulkan
{
	class Pipeline final : public rhi::Pipeline
	{
	public:
		Pipeline(VkDevice device, VkRenderPass renderPass, VkExtent2D extent);
		~Pipeline() override;

		bool Initialize(const Description& desc) override;

		void Bind() const override;

		void BindToCommandBuffer(VkCommandBuffer commandBuffer) const;

		[[nodiscard]] VkPipeline GetHandle() const noexcept;
		[[nodiscard]] VkPipelineLayout GetLayout() const noexcept;
	private:
		bool CreateLayout();

		VkDevice m_device{ VK_NULL_HANDLE };
		VkRenderPass m_renderPass{ VK_NULL_HANDLE };
		VkExtent2D m_extent{};
		VkPipelineLayout m_layout{ VK_NULL_HANDLE };
		VkPipeline m_pipeline{ VK_NULL_HANDLE };
	};
}