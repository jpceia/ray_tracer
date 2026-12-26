#ifndef EDGEDETECTOR_HPP
# define EDGEDETECTOR_HPP

# include <vector>
# include "Vector.hpp"

// Strategy that chooses the pixels to anti-alias. It only reads the image, so
// that rows can be examined in parallel; derived classes are the criteria.
class EdgeDetector
{
private:
    // non copyable
    EdgeDetector(const EdgeDetector& rhs);
    EdgeDetector& operator=(const EdgeDetector& rhs);

protected:
    EdgeDetector() {}

public:
    virtual ~EdgeDetector() {}

    // appends the columns of row i to anti-alias. The image has rows of width
    // pixels and is at least 2 x 2
    virtual void find_row(const vec3f* image, int width, int height, int i,
        std::vector<int>& columns) const = 0;
};

#endif
