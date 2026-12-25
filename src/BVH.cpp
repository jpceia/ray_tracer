#include <algorithm>
#include "BVH.hpp"

static const std::size_t LEAF_SIZE = 2;
// splitting at the median halves each level, so the depth stays far below this
static const int STACK_SIZE = 64;

namespace
{

// orders items by the center of their box along one axis
struct CenterLess
{
    std::size_t axis;

    CenterLess(std::size_t axis) : axis(axis) {}

    bool operator()(const BVH::Item& a, const BVH::Item& b) const
    {
        const BoundingBox* x = a.object->bounds();
        const BoundingBox* y = b.object->bounds();
        float u = x->min[axis] + x->max[axis];
        float v = y->min[axis] + y->max[axis];
        return u < v || (u == v && a.order < b.order);
    }
};

// keeps the closest of the hits, the first of the list on equal distances
void try_item(const BVH::Item& item, const Ray3f& ray, const Range& rng,
    HitRecord& rec, int& order)
{
    HitRecord hit;

    if (!item.object->hit(ray, rng, hit))
        return;
    if (order < 0 || hit.t < rec.t || (hit.t == rec.t && item.order < order))
    {
        rec = hit;
        rec.hittable = item.object;
        order = item.order;
    }
}

} // namespace

void BVH::build(const std::list<AHittable*>& hittables)
{
    _nodes.clear();
    _items.clear();
    _unbounded.clear();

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
        _build(0, _items.size());
}

// appends the node of the items [first, last) followed by its subtrees
void BVH::_build(std::size_t first, std::size_t last)
{
    Node node;
    BoundingBox centers;

    for (std::size_t i = first; i < last; ++i)
    {
        const BoundingBox* box = _items[i].object->bounds();
        node.box.extend(*box);
        centers.extend((box->min + box->max) * 0.5f);
    }
    node.first = static_cast<int>(first);
    node.count = static_cast<int>(last - first);
    node.right = 0;
    node.axis = 0;

    std::size_t index = _nodes.size();
    _nodes.push_back(node);
    if (last - first <= LEAF_SIZE)
        return;

    // split at the median of the axis along which the centers spread the most
    vec3f spread = centers.max - centers.min;
    std::size_t axis = 0;
    if (spread[1] > spread[axis])
        axis = 1;
    if (spread[2] > spread[axis])
        axis = 2;
    std::size_t middle = first + (last - first) / 2;
    std::nth_element(_items.begin() + first, _items.begin() + middle,
        _items.begin() + last, CenterLess(axis));

    _build(first, middle);
    int right = static_cast<int>(_nodes.size());
    _build(middle, last);
    _nodes[index].count = 0;
    _nodes[index].right = right;
    _nodes[index].axis = static_cast<int>(axis);
}

bool BVH::closest(const Ray3f& ray, const Range& rng, HitRecord& rec) const
{
    int order = -1;

    for (std::size_t i = 0; i < _unbounded.size(); ++i)
        try_item(_unbounded[i], ray, rng, rec, order);
    if (_nodes.empty())
        return order >= 0;

    int stack[STACK_SIZE];
    int size = 0;
    stack[size++] = 0;
    while (size > 0)
    {
        int index = stack[--size];
        const Node& node = _nodes[index];
        // boxes beyond the best hit cannot improve it
        if (!node.box.hit(ray, rng.min, order < 0 ? rng.max : rec.t))
            continue;
        if (node.count > 0)
        {
            for (int i = node.first; i < node.first + node.count; ++i)
                try_item(_items[i], ray, rng, rec, order);
            continue;
        }
        // visit the child on the side of the origin first (pushed last)
        bool backwards = ray.getDirection()[node.axis] < 0;
        stack[size++] = backwards ? index + 1 : node.right;
        stack[size++] = backwards ? node.right : index + 1;
    }
    return order >= 0;
}

bool BVH::occluded(const Ray3f& ray, const Range& rng, float max_dist) const
{
    HitRecord hit;

    for (std::size_t i = 0; i < _unbounded.size(); ++i)
        if (_unbounded[i].object->hit(ray, rng, hit) && hit.t < max_dist)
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
                if (_items[i].object->hit(ray, rng, hit) && hit.t < max_dist)
                    return true;
            continue;
        }
        stack[size++] = node.right;
        stack[size++] = index + 1;
    }
    return false;
}
