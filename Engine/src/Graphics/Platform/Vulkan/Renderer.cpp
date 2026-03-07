#include "Renderer.hpp"

#include <print>
#include <volk.h>

//temp
#include "Graphics/RHI/Buffers/IndexBuffer.hpp"
#include "Graphics/RHI/Buffers/VertexBuffer.hpp"
//#include "Graphics/RHI/Pipeline/Shader.hpp"
#include "Graphics/RHI/Pipeline/VertexLayout.hpp"
#include "Graphics/RHI/Resources/Material.hpp"
#include "Graphics/RHI/Resources/Mesh.hpp"
#include "Graphics/RHI/Resources/Texture.hpp"

#include "Graphics/RHI/Managers/ResourceManager.hpp"
#include "Core/Utils/Loader/FileLoader.hpp"
//--

#include "Graphics/Platform/Vulkan/Pipeline/Pipeline.hpp"
#include "Graphics/Platform/Vulkan/Pipeline/Shader.hpp"

namespace graphics::platform::vulkan
{
	static std::unique_ptr<rhi::ResourceManager> s_testResourceManager = nullptr;

	Renderer::~Renderer()
	{
		if (m_instance == VK_NULL_HANDLE || m_device == VK_NULL_HANDLE)
			return;

		vkDeviceWaitIdle(m_device);

		// temporarily needed here ofcourse
		s_testResourceManager.reset();

		for (auto& frame : m_frames)
		{
			vkDestroySemaphore(m_device, frame.imageAvailableSemaphore, nullptr);
			vkDestroyFence(m_device, frame.inFlightFence, nullptr);
		}
		for (auto semaphore : m_renderFinishedSemaphores)
			vkDestroySemaphore(m_device, semaphore, nullptr);

		vkDestroyCommandPool(m_device, m_commandPool, nullptr);

		for (auto fb : m_framebuffers)
			vkDestroyFramebuffer(m_device, fb, nullptr);

		vkDestroyRenderPass(m_device, m_renderpass, nullptr);

		for (auto imageView : m_swapchainImageViews)
			vkDestroyImageView(m_device, imageView, nullptr);

		vkDestroySwapchainKHR(m_device, m_swapchain, nullptr);

		vkDestroyDevice(m_device, nullptr);

		vkDestroySurfaceKHR(m_instance, m_surface, nullptr);

		vkDestroyDebugUtilsMessengerEXT(m_instance, m_debugMessenger, nullptr);

		vkDestroyInstance(m_instance, nullptr);
	}
	bool Renderer::Initialize(::platform::Window* window)
	{
		m_window = window;

		if (volkInitialize() != VK_SUCCESS)
		{
			std::fprintf(stderr, "Failed to initialize Volk\n");
			return false;
		}

		if (!CreateInstance())
		{
			std::fprintf(stderr, "Failed to create Vulkan instance\n");
			return false;
		}

		volkLoadInstance(m_instance);

		if (!SetupDebugMessenger())
		{
			std::fprintf(stderr, "Failed to set up debug messenger\n");
			return false;
		}

		if (!CreateSurface())
		{
			std::fprintf(stderr, "Failed to create window surface\n");
			return false;
		}

		if (!PickPhysicalDevice())
		{
			std::fprintf(stderr, "Failed to pick a suitable GPU\n");
			return false;
		}

		FindQueueFamilies();

		if (!CreateDevice())
		{
			std::fprintf(stderr, "Failed to create logical device\n");
			return false;
		}

		volkLoadDevice(m_device);

		if (!CreateSwapchain({
			static_cast<std::uint32_t>(m_window->GetWidth()), 
			static_cast<std::uint32_t>(m_window->GetHeight())
			}))
		{
			std::fprintf(stderr, "Failed to create swapchain\n");
			return false;
		}

		if (!CreateSwapchainImageViews())
		{
			std::fprintf(stderr, "Failed to create swapchain image views\n");
			return false;
		}

		if (!CreateRenderPass())
		{
			std::fprintf(stderr, "Failed to create render pass\n");
			return false;
		}

		if (!CreateFramebuffers())
		{
			std::fprintf(stderr, "Failed to create framebuffers\n");
			return false;
		}

		if (!CreateCommandPool())
		{
			std::fprintf(stderr, "Failed to create command pool\n");
			return false;
		}

		if (!CreateCommandBuffers())
		{
			std::fprintf(stderr, "Failed to create command buffers\n");
			return false;
		}

		if (!CreateSyncObjects())
		{
			std::fprintf(stderr, "Failed to create sync objects\n");
			return false;
		}

		auto vertexShaderSource = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/vk/basic.vert.spv");
		auto fragmentShaderSource = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/vk/basic.frag.spv");

		s_testResourceManager = std::make_unique<rhi::ResourceManager>(this);
		auto shader = s_testResourceManager->LoadShader("basic", {
			{
				{ rhi::ShaderStage::Vertex, vertexShaderSource },
				{ rhi::ShaderStage::Fragment, fragmentShaderSource }
			}
		});
		
		s_testResourceManager->LoadPipeline("basic_pipeline", {
			.shader = shader.get()
		});

		return true;
	}
	void Renderer::BeginFrame()
	{
		auto& frame = m_frames[m_currentFrame];

		// Wait for the previous use of this frame slot to finish
		vkWaitForFences(m_device, 1, &frame.inFlightFence, VK_TRUE, UINT64_MAX);
		vkResetFences(m_device, 1, &frame.inFlightFence);

		// Acquire the next swapchain image to render into
		vkAcquireNextImageKHR(m_device, m_swapchain, UINT64_MAX,
			frame.imageAvailableSemaphore, VK_NULL_HANDLE, &m_currentImageIndex);

		vkResetCommandBuffer(frame.commandBuffer, 0);

		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		vkBeginCommandBuffer(frame.commandBuffer, &beginInfo);

		VkClearValue clearColor{ .color = { { 0.3f, 0.4f, 0.4f, 1.0f } } };

		VkRenderPassBeginInfo renderPassInfo{};
		renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		renderPassInfo.renderPass = m_renderpass;
		renderPassInfo.framebuffer = m_framebuffers[m_currentImageIndex];
		renderPassInfo.renderArea.offset = { 0, 0 };
		renderPassInfo.renderArea.extent = m_extent;
		renderPassInfo.clearValueCount = 1;
		renderPassInfo.pClearValues = &clearColor;

		vkCmdBeginRenderPass(frame.commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

		// temporarily drawing
		auto pipeline = s_testResourceManager->GetPipeline("basic_pipeline").get();

		if (pipeline)
		{
			auto* vkPipeline = static_cast<Pipeline*>(pipeline);
			vkPipeline->BindToCommandBuffer(frame.commandBuffer);
			vkCmdDraw(frame.commandBuffer, 3, 1, 0, 0);
		}
	}
	void Renderer::EndFrame()
	{
		auto& frame = m_frames[m_currentFrame];

		vkCmdEndRenderPass(frame.commandBuffer);
		vkEndCommandBuffer(frame.commandBuffer);

		VkSemaphore renderFinished = m_renderFinishedSemaphores[m_currentImageIndex];

		VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.waitSemaphoreCount = 1;
		submitInfo.pWaitSemaphores = &frame.imageAvailableSemaphore;
		submitInfo.pWaitDstStageMask = &waitStage;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &frame.commandBuffer;
		submitInfo.signalSemaphoreCount = 1;
		submitInfo.pSignalSemaphores = &renderFinished;

		vkQueueSubmit(m_graphicsQueue.handle, 1, &submitInfo, frame.inFlightFence);

		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
		presentInfo.waitSemaphoreCount = 1;
		presentInfo.pWaitSemaphores = &renderFinished;
		presentInfo.swapchainCount = 1;
		presentInfo.pSwapchains = &m_swapchain;
		presentInfo.pImageIndices = &m_currentImageIndex;

		vkQueuePresentKHR(m_presentQueue.handle, &presentInfo);

		m_currentFrame = (m_currentFrame + 1) % MaxFramesInFlight;
	}

	std::unique_ptr<rhi::Mesh> Renderer::CreateMesh()
	{
		return nullptr;
	}
	std::unique_ptr<rhi::Shader> Renderer::CreateShader()
	{
		return std::make_unique<Shader>(m_device);
	}
	std::unique_ptr<rhi::VertexBuffer> Renderer::CreateVertexBuffer()
	{
		return nullptr;
	}
	std::unique_ptr<rhi::IndexBuffer> Renderer::CreateIndexBuffer()
	{
		return nullptr;
	}
	std::unique_ptr<rhi::VertexLayout> Renderer::CreateVertexLayout()
	{
		return nullptr;
	}
	std::unique_ptr<rhi::Material> Renderer::CreateMaterial()
	{
		return nullptr;
	}
	std::unique_ptr<rhi::Texture> Renderer::CreateTexture()
	{
		return nullptr;
	}
	std::unique_ptr<rhi::Pipeline> Renderer::CreatePipeline()
	{
		return std::make_unique<Pipeline>(m_device, m_renderpass, m_extent);
	}
}