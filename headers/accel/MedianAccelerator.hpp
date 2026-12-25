#ifndef MEDIANACCELERATOR_HPP
# define MEDIANACCELERATOR_HPP

# include "BVHAccelerator.hpp"

// Hierarchy split at the median: every node gets half of the shapes on each
// side. Very fast to build, and the tree is always balanced.
class MedianAccelerator : public BVHAccelerator
{
protected:
    Iterator _split(Iterator first, Iterator last, int depth, std::size_t& axis) const;

public:
    MedianAccelerator() {}
    virtual ~MedianAccelerator() {}
};

#endif
