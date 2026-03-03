#pragma once

namespace core::input::states
{
	struct AxisState
	{
		double current = .0f;
		double previous = .0f;
		inline [[nodiscard]] double GetDelta() const noexcept
		{
			return current - previous;
		}
	};
}