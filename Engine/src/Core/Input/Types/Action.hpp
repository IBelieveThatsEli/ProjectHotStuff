#pragma once

#include <cstdint>

namespace core::input::types
{
	enum class Action : std::uint8_t
	{
		Press,
		Release,
		Repeat,
	};
}