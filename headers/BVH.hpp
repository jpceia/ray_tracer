#ifndef BVH_HPP
# define BVH_HPP

# include <list>
# include <vector>
# include "hittable/AHittable.hpp"
# include "BoundingBox.hpp"

// Bounding volume hierarchy: a tree of boxes over the bounded shapes, so that a
// ray only tests the shapes near its path. Infinite shapes are tested directly.
// The results match testing every shape in the order of the list, except for
// false hits caused by rounding on very distant rays, which the boxes discard.
class BVH
{
public:
    void build(const std::list<AHittable*>& hittables);

    // closest hit; on equal distances the first shape of the list wins
    bool closest(const Ray3f& ray, const Range& rng, HitRecord& rec) const;

    // true if anything is hit closer than max_dist
    bool occluded(const Ray3f& ray, const Range& rng, float max_dist) const;

    struct Item
    {
        AHittable* object;
        int order; // position in the list of the scene
    };

private:
    struct Node
    {
        BoundingBox box;
        int first; // leaf: first item
        int count; // leaf: number of items, 0 for inner nodes
        int right; // inner node: second child (the first one follows the node)
        int axis;  // inner node: axis that separates the children
    };

    void _build(std::size_t first, std::size_t last);

    std::vector<Node> _nodes;
    std::vector<Item> _items;
    std::vector<Item> _unbounded;
};

#endif
