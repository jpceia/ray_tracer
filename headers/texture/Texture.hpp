#ifndef TEXTURE_HPP
# define TEXTURE_HPP

# include "Vector.hpp"

// Colour that changes over a surface
class Texture
{
private:
    // non copyable
    Texture(const Texture& rhs);
    Texture& operator=(const Texture& rhs);

protected:
    Texture() {}

public:
    virtual ~Texture() {}

    // components from 0 to 1; the texture repeats outside [0, 1) and v goes up
    virtual vec3f sample(float u, float v) const = 0;
};

#endif
