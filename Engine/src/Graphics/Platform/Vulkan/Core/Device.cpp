#include "Graphics/Platform/Vulkan/Renderer.hpp"

#include <set>

namespace graphics::platform::vulkan
{
	bool Renderer::PickPhysicalDevice()
	{
		std::uint32_t deviceCount = 0;
		vkEnumeratePhysicalDevices(m_instance, &deviceCount, nullptr);
		if (deviceCount == 0)
		{
			std::fprintf(stderr, "Failed to find GPUs with Vulkan support!\n");
			return false;
		}
		std::vector<VkPhysicalDevice> devices(deviceCount);
		vkEnumeratePhysicalDevices(m_instance, &deviceCount, devices.data());
		for (const auto& device : devices)
		{
			//VkPhysicalDeviceProperties deviceProperties;
			//vkGetPhysicalDeviceProperties(device, &deviceProperties);
			VkPhysicalDeviceFeatures deviceFeatures;
			vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

			if (!deviceFeatures.geometryShader)
				continue;

			m_physicalDevice = device;
			break;
		}

		return m_physicalDevice != VK_NULL_HANDLE;
	}
	void Renderer::FindQueueFamilies()
	{
		std::uint32_t queueFamilyCount = 0;
		vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyCount, nullptr);

		std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
		vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyCount, queueFamilies.data());

		std::uint32_t i = 0;
		bool queueFamilyFound = false;
		for (const auto& queueFamily : queueFamilies) {
			if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
				m_graphicsQueue.index = i;
				queueFamilyFound = true;
			}
			
			VkBool32 presentSupport = false;
			vkGetPhysicalDeviceSurfaceSupportKHR(m_physicalDevice, i, m_surface, &presentSupport);

			if (presentSupport) {
				m_presentQueue.index = i;
			}

			if (queueFamilyFound && presentSupport)
				return;
			
			i++;
		}
	}
	bool Renderer::CreateDevice()
	{
		std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
		std::set<std::uint32_t> uniqueQueueFamilies = {
			m_graphicsQueue.index,
			m_presentQueue.index
		};

		float queuePriority = 1.0f;
		for (std::uint32_t queueFamily : uniqueQueueFamilies) {
			VkDeviceQueueCreateInfo queueCreateInfo{};
			queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
			queueCreateInfo.queueFamilyIndex = queueFamily;
			queueCreateInfo.queueCount = 1;
			queueCreateInfo.pQueuePriorities = &queuePriority;
			queueCreateInfos.push_back(queueCreateInfo);
		}

		VkPhysicalDeviceFeatures deviceFeatures{};

		VkDeviceCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

		createInfo.queueCreateInfoCount = static_cast<std::uint32_t>(queueCreateInfos.size());
		createInfo.pQueueCreateInfos = queueCreateInfos.data();

		createInfo.pEnabledFeatures = &deviceFeatures;

		createInfo.enabledExtensionCount = static_cast<std::uint32_t>(deviceExtensions.size());
		createInfo.ppEnabledExtensionNames = deviceExtensions.data();

		createInfo.enabledLayerCount = static_cast<std::uint32_t>(validationLayers.size());
		createInfo.ppEnabledLayerNames = validationLayers.data();

		if (vkCreateDevice(m_physicalDevice, &createInfo, nullptr, &m_device) != VK_SUCCESS) 
			return false;

		vkGetDeviceQueue(m_device, m_graphicsQueue.index, 0, &m_graphicsQueue.handle);
		vkGetDeviceQueue(m_device, m_presentQueue.index, 0, &m_presentQueue.handle);
	}
}