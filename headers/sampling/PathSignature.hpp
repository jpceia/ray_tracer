#ifndef PATHSIGNATURE_HPP
# define PATHSIGNATURE_HPP

# include <cstddef>

class AHittable;

// What a ray met on its way: two neighbour pixels with the same path see the
// same things, so what lies between them can be interpolated
struct PathSignature
{
    static const int LEVELS = 4; // the direct hit and three reflections

    const AHittable* object[LEVELS];
    unsigned int shadows[LEVELS]; // one bit per light that does not arrive
    bool rough; // a wrinkled surface: it changes from pixel to pixel

    PathSignature() : rough(false)
    {
        for (int i = 0; i < LEVELS; ++i)
        {
            object[i] = NULL;
            shadows[i] = 0;
        }
    }

    bool operator==(const PathSignature& rhs) const
    {
        for (int i = 0; i < LEVELS; ++i)
            if (object[i] != rhs.object[i] || shadows[i] != rhs.shadows[i])
                return false;
        return rough == rhs.rough;
    }
};

#endif
