#pragma once

#include <string>
#include <cstdint>

struct GLFWwindow;

namespace platform
{
	class Window final
	{
	public:
		struct Description
		{
			std::int32_t width{ 1280 };
			std::int32_t height{ 720 };
			std::string title{ "HotStuff Engine" };
		};
	public:
		Window(Description& description);
		Window(Description&& description);
		~Window();

		[[nodiscard]] bool Initialize(bool useVulkan = false);
		
		void PollEvents() const;
		void SwapBuffers() const;
		
		[[nodiscard]] bool ShouldClose() const;

		[[nodiscard]] GLFWwindow* GetHandle() noexcept;
		[[nodiscard]] std::int32_t GetWidth() const noexcept;
		[[nodiscard]] std::int32_t GetHeight() const noexcept;
	private:
		GLFWwindow* m_handle{ nullptr };
		Description m_description;
	};
}