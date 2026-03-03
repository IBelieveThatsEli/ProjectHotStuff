#pragma once

#include <cstdint>

namespace core::input::types
{
	enum class MouseButton : std::uint8_t
    {
        _1 = 0,
        _2 = 1,
        _3 = 2,
        _4 = 3,
        _5 = 4,
        _6 = 5,
        _7 = 6,
        _8 = 7,
        Left = _1,
        Right = _2,
        Middle = _3,
        Unknown
    };
}