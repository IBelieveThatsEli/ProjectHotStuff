#include "EventBridge.hpp"

#include "Runtime/EventBus/EventBus.hpp"
#include "Core/Input/Types/Types.hpp"

#include <GLFW/glfw3.h>

namespace platform::eventbridge
{
	namespace cit = core::input::types;
    
    static cit::Key ConvertGLFWKey(std::int32_t glfwKey)
    {
        if (glfwKey < static_cast<int>(cit::Key::Unknown) || glfwKey > static_cast<int>(cit::Key::Menu))
            return cit::Key::Unknown;
        return static_cast<cit::Key>(glfwKey);
    }
    static cit::Action ConvertGLFWAction(std::int32_t glfwAction)
    {
        switch (glfwAction)
        {
        case GLFW_PRESS:
            return cit::Action::Press;
        case GLFW_RELEASE:
            return cit::Action::Release;
        case GLFW_REPEAT:
            return cit::Action::Repeat;
        default:
            return cit::Action::Release;
        }
    }
    static cit::Mod ConvertGLFWMod(std::int32_t glfwMod)
    {
        cit::Mod mod = cit::Mod::None;

        if (glfwMod & GLFW_MOD_SHIFT)     mod |= cit::Mod::Shift;
        if (glfwMod & GLFW_MOD_CONTROL)   mod |= cit::Mod::Control;
        if (glfwMod & GLFW_MOD_ALT)       mod |= cit::Mod::Alt;
        if (glfwMod & GLFW_MOD_SUPER)     mod |= cit::Mod::Super;
        if (glfwMod & GLFW_MOD_CAPS_LOCK) mod |= cit::Mod::CapsLock;
        if (glfwMod & GLFW_MOD_NUM_LOCK)  mod |= cit::Mod::NumLock;

        return mod;
    }
    static cit::MouseButton ConvertGLFWMouseButton(std::int32_t glfwMouseButton)
    {
        if (glfwMouseButton < 0 || glfwMouseButton > 7)
        {
            return cit::MouseButton::_1;
        }

        return static_cast<cit::MouseButton>(glfwMouseButton);
    }

	void FramebufferCallback(std::int32_t width, std::int32_t height)
	{
        runtime::EventBus::Get()
			.Dispatch<runtime::FramebufferCallback>(width, height);
	}
	void KeyCallback(std::int32_t key, std::int32_t scancode, std::int32_t action, std::int32_t mods)
	{
		cit::Key convertedKey = ConvertGLFWKey(key);
		cit::Action convertedAction = ConvertGLFWAction(action);
        cit::Mod convertedMod = ConvertGLFWMod(mods);
        runtime::EventBus::Get()
			.Dispatch<runtime::KeyCallback>(convertedKey, scancode, convertedAction, convertedMod);
	}
	void CursorPosCallback(double x, double y)
	{
		runtime::EventBus::Get()
			.Dispatch<runtime::CursorPosCallback>(x, y);
	}
	void CursorEnterCallback(std::int32_t entered)
	{
		runtime::EventBus::Get()
			.Dispatch<runtime::CursorEnterCallback>(entered == GLFW_TRUE);
	}
	void MouseButtonCallback(std::int32_t mousebutton, std::int32_t action, std::int32_t mods)
	{
		cit::MouseButton convertedButton = ConvertGLFWMouseButton(mousebutton);
        cit::Action convertedAction = ConvertGLFWAction(action);
        cit::Mod convertedMod = ConvertGLFWMod(mods);
        runtime::EventBus::Get()
			.Dispatch<runtime::MouseButtonCallback>(convertedButton, convertedAction, convertedMod);
	}
	void ScrollCallback(double x, double y)
	{
		runtime::EventBus::Get()
			.Dispatch<runtime::ScrollbackCallback>(x, y);
	}
	void WindowCloseCallback()
	{
		runtime::EventBus::Get()
			.Dispatch<runtime::WindowCloseCallback>();
	}
	void WindowFocusCallback(std::int32_t focused)
	{
		runtime::EventBus::Get()
			.Dispatch<runtime::WindowFocusCallback>(focused == GLFW_TRUE);
	}
}