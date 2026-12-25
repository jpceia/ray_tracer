#include <cmath>
#include <stdexcept>
#include "texture/ImageTexture.hpp"

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_ONLY_BMP
#define STBI_MAX_DIMENSIONS 16384
#include <stb_image.h>

ImageTexture::ImageTexture(const std::string& file)
{
    int channels;
    unsigned char* data = stbi_load(file.c_str(), &_width, &_height, &channels, 3);

    if (data == NULL)
        throw std::runtime_error("Could not read image " + file + ": " + stbi_failure_reason());
    _rgb.assign(data, data + static_cast<std::size_t>(_width) * _height * 3);
    stbi_image_free(data);
}

vec3f ImageTexture::_texel(int x, int y) const
{
    x = (x % _width + _width) % _width;
    y = (y % _height + _height) % _height;
    const unsigned char* p = &_rgb[(static_cast<std::size_t>(y) * _width + x) * 3];
    vec3f colour;
    for (std::size_t c = 0; c < 3; ++c)
        colour[c] = p[c] / 255.0f;
    return colour;
}

vec3f ImageTexture::sample(float u, float v) const
{
    // position in texels, with the centers at whole numbers
    float x = (u - std::floor(u)) * _width - 0.5f;
    float y = (1 - (v - std::floor(v))) * _height - 0.5f;
    if (!(x > -1 && y > -1 && x < _width && y < _height)) // not a number
        return vec3f();
    int left = static_cast<int>(std::floor(x));
    int top = static_cast<int>(std::floor(y));
    float right = x - left;
    float down = y - top;

    vec3f upper = _texel(left, top) * (1 - right) + _texel(left + 1, top) * right;
    vec3f lower = _texel(left, top + 1) * (1 - right) + _texel(left + 1, top + 1) * right;
    return upper * (1 - down) + lower * down;
}
