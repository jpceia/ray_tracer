#include <algorithm>
#include "accel/SAHAccelerator.hpp"

SAHAccelerator::Iterator SAHAccelerator::_split(Iterator first, Iterator last,
    int depth, std::size_t& axis) const
{
    if (depth >= MAX_SAH_DEPTH)
        return BVHAccelerator::_split(first, last, depth, axis);

    std::size_t count = last - first;
    std::vector<float> area_after(count); // of the box of the items [i, count)
    std::size_t best_size = count / 2;
    float best_cost = -1;
    axis = 0;

    for (std::size_t a = 0; a < 3; ++a)
    {
        std::sort(first, last, CenterLess(a));

        BoundingBox box;
        for (std::size_t i = count; i-- > 1;)
        {
            box.extend(*first[i].object->bounds());
            area_after[i] = box.area();
        }
        box = BoundingBox();
        for (std::size_t i = 1; i < count; ++i)
        {
            box.extend(*first[i - 1].object->bounds());
            float cost = box.area() * i + area_after[i] * (count - i);
            if (best_cost < 0 || cost < best_cost)
            {
                best_cost = cost;
                best_size = i;
                axis = a;
            }
        }
    }
    std::sort(first, last, CenterLess(axis));
    return first + best_size;
}
