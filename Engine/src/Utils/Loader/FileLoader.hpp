#pragma once

#include <vector>
#include <string_view>
#include <cstddef>

namespace utils::loader
{
	std::vector<std::byte> LoadFileToByteVector(std::string_view filepath);
}