#pragma once

#include "Graphics/RHI/Renderer.hpp"
#define VK_EXT_debug_utils 1
#include <volk.h>

#include <array>
#include <vector>

namespace graphics::platform::vulkan
{
	class Renderer final : public rhi::Renderer
	{
	public:
		static constexpr std::uint32_t MaxFramesInFlight = 2;

		struct Queue
		{
			VkQueue handle{ VK_NULL_HANDLE };
			std::uint32_t index{ UINT32_MAX };
		};

		struct FrameData
		{
			VkCommandBuffer commandBuffer{ VK_NULL_HANDLE };
			VkSemaphore     imageAvailableSemaphore{ VK_NULL_HANDLE }; // safe to index by frame: consumed before fence fires
			VkFence         inFlightFence{ VK_NULL_HANDLE };
		};

		~Renderer() override;
		bool Initialize(::platform::Window* window) override;
		void BeginFrame() override;
		void EndFrame() override;

		std::unique_ptr<rhi::Mesh> CreateMesh() override;
		std::unique_ptr<rhi::Shader> CreateShader() override;
		std::unique_ptr<rhi::VertexBuffer> CreateVertexBuffer() override;
		std::unique_ptr<rhi::IndexBuffer> CreateIndexBuffer() override;
		std::unique_ptr<rhi::VertexLayout> CreateVertexLayout() override;
		std::unique_ptr<rhi::Material> CreateMaterial() override;
		std::unique_ptr<rhi::Texture> CreateTexture() override;
		std::unique_ptr<rhi::Pipeline> CreatePipeline() override;
	private:
		bool CreateInstance();
		bool CheckValidationLayerSupport();
		bool SetupDebugMessenger();
		bool CreateSurface();
		bool PickPhysicalDevice();
		void FindQueueFamilies();
		bool CreateDevice();
		bool CreateSwapchain(VkExtent2D extent);
		bool CreateSwapchainImageViews();
		bool CreateRenderPass();
		bool CreateFramebuffers();
		bool CreateCommandPool();
		bool CreateCommandBuffers();
		bool CreateSyncObjects();

		static constexpr std::array<const char*, 1> validationLayers = {
			"VK_LAYER_KHRONOS_validation"
		};

		static constexpr std::array<const char*, 1> deviceExtensions = {
			VK_KHR_SWAPCHAIN_EXTENSION_NAME
		};

		VkInstance					m_instance{ VK_NULL_HANDLE };
		VkDebugUtilsMessengerEXT	m_debugMessenger{ VK_NULL_HANDLE };
		VkSurfaceKHR				m_surface{ VK_NULL_HANDLE };
		VkPhysicalDevice			m_physicalDevice{ VK_NULL_HANDLE };
		VkDevice					m_device{ VK_NULL_HANDLE };
		VkSwapchainKHR				m_swapchain{ VK_NULL_HANDLE };
		VkRenderPass				m_renderpass{ VK_NULL_HANDLE };
		Queue						m_graphicsQueue;
		Queue						m_presentQueue;
		std::vector<VkImage>		m_swapchainImages;
		std::vector<VkImageView>	m_swapchainImageViews;
		VkExtent2D					m_extent;
		VkFormat					m_swapchainImageFormat;

		std::vector<VkSemaphore> m_renderFinishedSemaphores;

		std::array<FrameData, MaxFramesInFlight> m_frames;
		VkCommandPool				m_commandPool{ VK_NULL_HANDLE };
		std::vector<VkFramebuffer>	m_framebuffers;
		std::uint32_t				m_currentFrame = 0;
		std::uint32_t				m_currentImageIndex = 0;
	};
}