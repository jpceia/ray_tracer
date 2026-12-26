#ifndef IMAGETEXTURE_HPP
# define IMAGETEXTURE_HPP

# include <string>
# include <vector>
# include "Texture.hpp"

// A PNG, JPEG or BMP image, sampled with bilinear filtering
class ImageTexture : public Texture
{
private:
    int _width;
    int _height;
    std::vector<unsigned char> _rgb; // rows from the top

    vec3f _texel(int x, int y) const; // wraps around the edges

public:
    // throws std::runtime_error if the file cannot be read
    ImageTexture(const std::string& file);

    vec3f sample(float u, float v) const;
};

#endif
