#pragma once

#include <cstdint>

namespace core::input::states
{
	struct ButtonState
	{
		std::uint8_t current : 1;
		std::uint8_t previous : 1;
		inline [[nodiscard]] bool IsDown() const noexcept
		{
			return current;
		}
		inline [[nodiscard]]  bool WasPressed() const noexcept
		{
			return current && !previous;
		}
		inline [[nodiscard]]  bool WasReleased() const noexcept
		{
			return !current && previous;
		}
	};
}