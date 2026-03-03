#pragma once

#include "Core/Input/Types/Types.hpp"
#include "Core/Input/States/States.hpp"

#include <functional>
#include <unordered_map>
#include <any>
#include <typeindex>
#include <vector>


namespace runtime
{
	namespace ci = core::input;
    namespace cit = ci::types;

    using FramebufferCallback = std::function<void(std::int32_t, std::int32_t)>;
    using KeyCallback = std::function<void(cit::Key, std::int32_t, cit::Action, cit::Mod)>;
    using CursorPosCallback = std::function<void(double, double)>;
    using CursorEnterCallback = std::function<void(bool)>;
    using MouseButtonCallback = std::function<void(cit::MouseButton, cit::Action, cit::Mod)>;
    using ScrollbackCallback = std::function<void(double, double)>;
    using WindowCloseCallback = std::function<void()>;
    using WindowFocusCallback = std::function<void(bool)>;
    using GamepadConnectionCallback = std::function<void(std::int32_t, bool)>;
    using GamepadButtonCallback = std::function<void(cit::GamepadButton, cit::Action)>;
    using GamepadAxisCallback = std::function<void(cit::GamepadAxis, float)>;

    class EventBus final
    {
    public:
        static EventBus& Get()
        {
            static EventBus instance;
            return instance;
		}
		template<typename Callback>
        void Register(Callback&& callback)
        {
			auto& list = m_register[typeid(Callback)];
			list.emplace_back(std::move(callback));
		}
        template<typename Callback, typename ...Args>
        void Dispatch(Args&&... args)
        {
			auto it = m_register.find(typeid(Callback));
            
            if (it == m_register.end())
                return;

			for (auto& callback : it->second)
            {
                std::any_cast<Callback&>(callback)(std::forward<Args>(args)...);
            }
        }
    private:
		std::unordered_map<std::type_index, std::vector<std::any>> m_register;
    };
}