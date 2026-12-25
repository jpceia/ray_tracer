#ifndef BVHACCELERATOR_HPP
# define BVHACCELERATOR_HPP

# include <vector>
# include "Accelerator.hpp"
# include "BoundingBox.hpp"

// Bounding volume hierarchy: a binary tree of boxes. Each node has a box around
// all the shapes below it, so a ray that misses the box skips the whole branch.
//
// Build: the shapes of a node are split in two groups, again and again, until at
// most LEAF_SIZE remain. This class builds and searches the tree; each derived
// class chooses the groups by implementing _split.
// Infinite shapes have no box: they are kept apart and always tested.
//
// Layout: the nodes are stored in one array in depth first order, so the first
// child of a node is the next element and only the second needs an index.
//
// The results match the linear search, except for false hits caused by
// rounding on very distant rays, which the boxes discard.
class BVHAccelerator : public Accelerator
{
private:
    static const std::size_t LEAF_SIZE = 2;
    // room for the pending nodes of a query: more than the depth of the tree
    static const int STACK_SIZE = 64;

    struct Node
    {
        BoundingBox box;
        int first; // leaf: first item
        int count; // leaf: number of items, 0 for inner nodes
        int right; // inner node: second child
        int axis;  // inner node: axis that separates the children
    };

    std::vector<Node> _nodes;
    std::vector<Item> _items;     // bounded shapes, grouped by leaf
    int _depth;
    std::vector<Item> _unbounded; // infinite shapes

    // appends the node of the items [first, last) followed by its subtrees
    void _build_node(std::size_t first, std::size_t last, int depth);

protected:
    typedef std::vector<Item>::iterator Iterator;

    // orders items by the center of their box along one axis
    struct CenterLess
    {
        std::size_t axis;

        CenterLess(std::size_t axis) : axis(axis) {}
        bool operator()(const Item& a, const Item& b) const;
    };

    // Reorders [first, last) into two groups and returns where the second one
    // starts, which must be strictly inside the range. Sets the axis along which
    // the first group comes before the second.
    virtual Iterator _split(Iterator first, Iterator last, int depth, std::size_t& axis) const = 0;

    // two halves at the median of the axis along which the centers spread the most
    static Iterator _split_at_median(Iterator first, Iterator last, std::size_t& axis);

    BVHAccelerator() : _depth(0) {}

public:
    virtual ~BVHAccelerator() {}

    void build(const std::list<AHittable*>& hittables);
    bool closest(const Ray3f& ray, const Range& rng, HitRecord& rec) const;
    bool occluded(const Ray3f& ray, const Range& rng, float max_dist) const;

    // levels below the root
    int depth() const { return _depth; }
};

#endif
