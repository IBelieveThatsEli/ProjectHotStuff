#include "FileLoader.hpp"

#include <fstream>

namespace utils::loader
{
	std::vector<std::byte> LoadFileToByteVector(std::string_view filepath)
	{
		auto file = std::ifstream(filepath.data(), std::ios::binary | std::ios::ate);

		if (!file.is_open())
		{
			return {};
		}

		auto fileSize = file.tellg();
		std::vector<std::byte> buffer(static_cast<size_t>(fileSize));
		file.seekg(0);
		file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
		file.close();

		return buffer;
	}
}