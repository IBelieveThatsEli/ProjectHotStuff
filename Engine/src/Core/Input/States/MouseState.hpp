#pragma once

#include "ButtonState.hpp"
#include "AxisState.hpp"
#include "Core/Input/Types/MouseButton.hpp"

#include <array>

namespace core::input::states
{
	struct MouseState
	{
		std::array<ButtonState, static_cast<size_t>(types::MouseButton::Unknown) + 1> buttons{};
		AxisState x;
		AxisState y;
		AxisState wheel;
	};
}