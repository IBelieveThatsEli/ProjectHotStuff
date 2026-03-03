#pragma once

#include "Core/Input/States/MouseState.hpp"

namespace core::input::devices
{
	class MouseDevice final
	{
	public:
		void Update()
		{
			for (auto& button : m_state.Buttons)
			{
				button.previous = button.current;
			}

			m_state.x.previous = m_state.x.current;
			m_state.y.previous = m_state.y.current;
			m_state.wheel.previous = m_state.wheel.current;
		}
		void SetPosition(double x, double y)
		{
			m_state.position.current.x = x;
			m_state.position.current.y = y;
		}
		void SetButton(Button button, bool down)
		{
			m_state.buttons[static_cast<std::size_t>(button)].current = down;
		}
		void AddScroll(double delta)
		{
			m_state.wheel.current += delta;
		}
		[[nodiscard]] const states::MouseState& GetState() const noexcept
		{
			return m_state;
		}
	private:
		states::MouseState m_state;
	};
}