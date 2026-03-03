#pragma once

#include <cstdint>

namespace platform::eventbridge
{
	void FramebufferCallback(std::int32_t width, std::int32_t height);
	void KeyCallback(std::int32_t key, std::int32_t scancode, std::int32_t action, std::int32_t mods);
	void CursorPosCallback(double x, double y);
	void CursorEnterCallback(std::int32_t entered);
	void MouseButtonCallback(std::int32_t mousebutton, std::int32_t action, std::int32_t mods);
	void ScrollCallback(double x, double y);
	void WindowCloseCallback();
	void WindowFocusCallback(std::int32_t focused);
}