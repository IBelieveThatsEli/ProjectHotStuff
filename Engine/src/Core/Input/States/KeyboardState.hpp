#pragma once

#include "ButtonState.hpp"
#include "Core/Input/Types/Key.hpp"

#include <array>

namespace core::input::states
{
	struct KeyboardState
	{
		std::array<ButtonState, static_cast<size_t>(types::Key::Unknown) + 1> keys{};
	};
}