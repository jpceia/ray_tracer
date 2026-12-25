#include "accel/MedianAccelerator.hpp"

MedianAccelerator::Iterator MedianAccelerator::_split(Iterator first, Iterator last,
    int depth, std::size_t& axis) const
{
    (void)depth; // halving keeps the tree shallow
    return _split_at_median(first, last, axis);
}
