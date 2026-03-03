#pragma once

#include "ButtonState.hpp"
#include "AxisState.hpp"
#include "Core/Input/Types/GamepadButton.hpp"
#include "Core/Input/Types/GamepadAxis.hpp"

#include <array>

namespace core::input::states
{
	struct GamepadState
	{
		bool connected = false;

		std::array<ButtonState, static_cast<size_t>(types::GamepadButton::DPadLeft) + 1> buttons{};
		std::array<AxisState, static_cast<size_t>(types::GamepadAxis::RightTrigger) + 1> axes{};
	};
}