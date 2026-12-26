#ifndef GRADIENTEDGES_HPP
# define GRADIENTEDGES_HPP

# include "antialias/EdgeDetector.hpp"

// Pixels where the colour changes: the squared length of the gradient, taken
// from the neighbours on both sides, is above a threshold
class GradientEdges : public EdgeDetector
{
private:
    const float _threshold;

public:
    GradientEdges(float threshold);

    void find_row(const vec3f* image, int width, int height, int i,
        std::vector<int>& columns) const;
};

#endif
