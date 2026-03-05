#pragma once

#include <string>
#include <string_view>
#include <memory>
#include <unordered_map>

namespace graphics::rhi
{
	template <typename T>
	class ResourceCache
	{
	public:
		void Add(std::string_view key, std::shared_ptr<T> resource)
		{
			m_cache[key.data()] = std::move(resource);
		}
		std::shared_ptr<T> Get(std::string_view key) const
		{
			auto it = m_cache.find(key.data());
			return it != m_cache.end() ? it->second : nullptr;
		}
		bool Has(std::string_view key) const
		{
			return m_cache.contains(key.data());
		}
		void Unload(std::string_view key)
		{
			m_cache.erase(key.data());
		}
		void UnloadAll()
		{
			m_cache.clear();
		}
	private:
		std::unordered_map<std::string, std::shared_ptr<T>> m_cache;
	};
}