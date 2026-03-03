#pragma once

#include <cstdint>

namespace core::input::types
{
	enum class GamepadAxis : std::uint8_t
	{
		LeftX,
		LeftY,
		RightX,
		RightY,
		LeftTrigger,
		RightTrigger,
	};
}