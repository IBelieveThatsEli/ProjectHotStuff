#pragma once

#include <string_view>
#include <cstdint>

namespace utils::loader
{
    struct ImageData
    {
        std::uint8_t* pixels = nullptr;
        std::int32_t width = 0;
        std::int32_t height = 0;
        std::int32_t channels = 0;
    };

    ImageData LoadImage(std::string_view filepath);

    void FreeImage(ImageData& image);
}