#ifndef SAHACCELERATOR_HPP
# define SAHACCELERATOR_HPP

# include "BVHAccelerator.hpp"

// Hierarchy split with the surface area heuristic. A ray from anywhere hits a box
// with a probability proportional to its area, so for every axis and every cut
// point the expected work is
//
//     area(first group) * size(first group) + area(second) * size(second)
//
// and the cheapest cut is used. It only depends on the shapes, not on the camera.
// Slower to build than the median split, faster to trace.
class SAHAccelerator : public BVHAccelerator
{
private:
    // below this depth the median is used, so that the tree cannot degenerate
    static const int MAX_SAH_DEPTH = 32;

protected:
    Iterator _split(Iterator first, Iterator last, int depth, std::size_t& axis) const;

public:
    SAHAccelerator() {}
    virtual ~SAHAccelerator() {}
};

#endif
