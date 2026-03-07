#include "Graphics/Platform/Vulkan/Renderer.hpp"

namespace graphics::platform::vulkan
{
	bool Renderer::CreateCommandPool()
	{
		VkCommandPoolCreateInfo poolInfo{};
		poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
		poolInfo.queueFamilyIndex = m_graphicsQueue.index;
		poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
		if (vkCreateCommandPool(m_device, &poolInfo, nullptr, &m_commandPool) != VK_SUCCESS)
		{
			std::fprintf(stderr, "Failed to create command pool\n");
			return false;
		}
		return true;
	}
	bool Renderer::CreateCommandBuffers()
	{
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.commandPool = m_commandPool;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandBufferCount = 1;

		for (auto& frame : m_frames)
		{
			if (vkAllocateCommandBuffers(m_device, &allocInfo, &frame.commandBuffer) != VK_SUCCESS)
			{
				std::fprintf(stderr, "Failed to allocate command buffer\n");
				return false;
			}
		}

		return true;
	}
	bool Renderer::CreateSyncObjects()
	{
		VkSemaphoreCreateInfo semaphoreInfo{};
		semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

		VkFenceCreateInfo fenceInfo{};
		fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
		fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

		// imageAvailableSemaphore: safe per-frame — the fence guarantees the submit
		// has waited on (consumed) it before we reuse the frame slot
		for (auto& frame : m_frames)
		{
			if (vkCreateSemaphore(m_device, &semaphoreInfo, nullptr, &frame.imageAvailableSemaphore) != VK_SUCCESS ||
				vkCreateFence(m_device, &fenceInfo, nullptr, &frame.inFlightFence) != VK_SUCCESS)
			{
				std::fprintf(stderr, "Failed to create per-frame sync objects\n");
				return false;
			}
		}

		// renderFinishedSemaphore: must be per swapchain image — the present engine holds
		// a reference to it until the image is re-acquired, which the fence does NOT track
		m_renderFinishedSemaphores.resize(m_swapchainImages.size());
		for (auto& semaphore : m_renderFinishedSemaphores)
		{
			if (vkCreateSemaphore(m_device, &semaphoreInfo, nullptr, &semaphore) != VK_SUCCESS)
			{
				std::fprintf(stderr, "Failed to create per-image render finished semaphore\n");
				return false;
			}
		}

		return true;
	}
}