#include "ImageLoader.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <cstdio>

namespace utils::loader
{
    ImageData LoadImage(std::string_view filepath)
    {
        ImageData result{};

        // TOOD
        // Force 4-channel RGBA so Texture::Initialize can always use GL_RGBA
        result.pixels = stbi_load(
            filepath.data(),
            &result.width,
            &result.height,
            &result.channels,
            STBI_rgb_alpha
        );

        if (!result.pixels)
        {
            std::fprintf(stderr, "Failed to load image '%s': %s\n",
                filepath.data(), stbi_failure_reason());
        }

        return result;
    }

    void FreeImage(ImageData& image)
    {
        if (image.pixels)
        {
            stbi_image_free(image.pixels);
            image.pixels = nullptr;
        }
    }
}