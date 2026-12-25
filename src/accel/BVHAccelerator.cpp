#include <algorithm>
#include "accel/BVHAccelerator.hpp"

bool BVHAccelerator::CenterLess::operator()(const Item& a, const Item& b) const
{
    const BoundingBox* x = a.object->bounds();
    const BoundingBox* y = b.object->bounds();
    float u = x->min[axis] + x->max[axis];
    float v = y->min[axis] + y->max[axis];
    return u < v || (u == v && a.order < b.order);
}

BVHAccelerator::Iterator BVHAccelerator::_split(Iterator first, Iterator last,
    int depth, std::size_t& axis) const
{
    (void)depth; // halving keeps the tree shallow
    BoundingBox centers;
    for (Iterator it = first; it != last; ++it)
    {
        const BoundingBox* box = it->object->bounds();
        centers.extend((box->min + box->max) * 0.5f);
    }
    vec3f spread = centers.max - centers.min;
    axis = 0;
    if (spread[1] > spread[axis])
        axis = 1;
    if (spread[2] > spread[axis])
        axis = 2;
    Iterator middle = first + (last - first) / 2;
    std::nth_element(first, middle, last, CenterLess(axis));
    return middle;
}

void BVHAccelerator::build(const std::list<AHittable*>& hittables)
{
    _nodes.clear();
    _items.clear();
    _unbounded.clear();
    _depth = 0;

    int order = 0;
    for (std::list<AHittable*>::const_iterator it = hittables.begin(); it != hittables.end(); ++it)
    {
        Item item;
        item.object = *it;
        item.order = order++;
        if (item.object->bounds() == NULL)
            _unbounded.push_back(item);
        else
            _items.push_back(item);
    }
    if (!_items.empty())
        _build_node(0, _items.size(), 0);
}

void BVHAccelerator::_build_node(std::size_t first, std::size_t last, int depth)
{
    Node node;

    for (std::size_t i = first; i < last; ++i)
        node.box.extend(*_items[i].object->bounds());
    _depth = std::max(_depth, depth);
    node.first = static_cast<int>(first);
    node.count = static_cast<int>(last - first);
    node.right = 0;
    node.axis = 0;

    std::size_t index = _nodes.size();
    _nodes.push_back(node);
    if (last - first <= LEAF_SIZE)
        return;

    std::size_t axis = 0;
    std::size_t middle = _split(_items.begin() + first, _items.begin() + last,
        depth, axis) - _items.begin();

    _build_node(first, middle, depth + 1);
    int right = static_cast<int>(_nodes.size());
    _build_node(middle, last, depth + 1);
    _nodes[index].count = 0;
    _nodes[index].right = right;
    _nodes[index].axis = static_cast<int>(axis);
}

bool BVHAccelerator::closest(const Ray3f& ray, const Range& rng, HitRecord& rec) const
{
    Closest best(rec);

    for (std::size_t i = 0; i < _unbounded.size(); ++i)
        test_closest(_unbounded[i], ray, rng, best);
    if (_nodes.empty())
        return best.found();

    int stack[STACK_SIZE];
    int size = 0;
    stack[size++] = 0;
    while (size > 0)
    {
        int index = stack[--size];
        const Node& node = _nodes[index];
        // boxes beyond the best hit cannot improve it
        if (!node.box.hit(ray, rng.min, best.found() ? rec.t : rng.max))
            continue;
        if (node.count > 0)
        {
            for (int i = node.first; i < node.first + node.count; ++i)
                test_closest(_items[i], ray, rng, best);
            continue;
        }
        // visit the child on the side of the origin first (pushed last)
        bool backwards = ray.getDirection()[node.axis] < 0;
        stack[size++] = backwards ? index + 1 : node.right;
        stack[size++] = backwards ? node.right : index + 1;
    }
    return best.found();
}

bool BVHAccelerator::occluded(const Ray3f& ray, const Range& rng, float max_dist) const
{
    for (std::size_t i = 0; i < _unbounded.size(); ++i)
        if (test_occluder(_unbounded[i], ray, rng, max_dist))
            return true;
    if (_nodes.empty())
        return false;

    int stack[STACK_SIZE];
    int size = 0;
    stack[size++] = 0;
    while (size > 0)
    {
        int index = stack[--size];
        const Node& node = _nodes[index];
        if (!node.box.hit(ray, rng.min, max_dist))
            continue;
        if (node.count > 0)
        {
            for (int i = node.first; i < node.first + node.count; ++i)
                if (test_occluder(_items[i], ray, rng, max_dist))
                    return true;
            continue;
        }
        stack[size++] = node.right;
        stack[size++] = index + 1;
    }
    return false;
}
