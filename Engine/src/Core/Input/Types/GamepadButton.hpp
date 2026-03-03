#pragma once

#include <cstdint>

namespace core::input::types
{
	enum class GamepadButton : std::uint8_t
	{
		A,
		B,
		X,
		Y,
		LeftBumper,
		RightBumper,
		Back,
		Start,
		Guide,
		LeftThumb,
		RightThumb,
		DPadUp,
		DPadRight,
		DPadDown,
		DPadLeft,
	};
}