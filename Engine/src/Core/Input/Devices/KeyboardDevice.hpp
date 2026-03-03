#pragma once

#include "Core/Input/States/KeyboardState.hpp"

namespace core::input::devices
{
	class KeyboardDevice final
	{
	public:
		void Update()
		{
			for (auto& key : m_state.keys)
			{
				key.previous = key.current;
			}
		}
		void SetKey(Key key, bool down)
		{
			m_state.keys[static_cast<std::size_t>(key)].current = down;
		}
		[[nodiscard]] const states::KeyboardState& GetState() const noexcept
		{
			return m_state;
		}
	private:
		states::KeyboardState m_state;
	};
}