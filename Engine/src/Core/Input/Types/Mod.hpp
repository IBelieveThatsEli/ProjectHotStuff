#pragma once

#include <cstdint>

namespace core::input::types
{
	enum class Mod : std::uint8_t
	{
        None = 0x00,
        Shift = 0x01,
        Control = 0x02,
        Alt = 0x04,
        Super = 0x08,
        CapsLock = 0x10,
        NumLock = 0x20
	};
    inline Mod operator|(Mod a, Mod b)
    {
        return static_cast<Mod>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
    }
    inline Mod& operator|=(Mod& a, Mod b)
    {
        a = a | b;
        return a;
    }
    inline bool HasMod(Mod value, Mod flag)
    {
        return (static_cast<uint8_t>(value) & static_cast<uint8_t>(flag)) != 0;
    }
}