#ifndef PATHSIGNATURE_HPP
# define PATHSIGNATURE_HPP

# include <cstddef>

class AHittable;

// What a ray met on its way: two neighbour pixels with the same path see the
// same things, so what lies between them can be interpolated. Only a hash is
// kept, because there is one signature per pixel of the image.
struct PathSignature
{
    unsigned int hash;
    bool rough; // a wrinkled surface: it changes from pixel to pixel

    PathSignature() : hash(2166136261u), rough(false) {}

    // one surface of the path: the shape hit and one bit per light that does not
    // arrive there. level is 0 for the direct hit, then one per reflection
    void add(int level, const AHittable* object, unsigned int shadows)
    {
        const std::size_t address = reinterpret_cast<std::size_t>(object);
        mix(static_cast<unsigned int>(level));
        mix(static_cast<unsigned int>(address));
        mix(static_cast<unsigned int>(address >> 16 >> 16));
        mix(shadows);
    }

    bool operator==(const PathSignature& rhs) const
    {
        return hash == rhs.hash && rough == rhs.rough;
    }

private:
    void mix(unsigned int value) // FNV-1a
    {
        hash = (hash ^ value) * 16777619u;
    }
};

#endif
