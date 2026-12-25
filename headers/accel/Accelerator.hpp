#ifndef ACCELERATOR_HPP
# define ACCELERATOR_HPP

# include <list>
# include "hittable/AHittable.hpp"

// Answers, for a ray, which shape of the scene it hits.
//
// This is the only interface the renderer knows. A derived class chooses how
// the shapes are organised; every one of them must give the same answers:
//
//  - closest() keeps the hit with the smallest distance and, on equal
//    distances, the shape that comes first in the scene;
//  - occluded() is true if any shape is hit before max_dist.
//
// Usage: build() once, then any number of queries. The queries do not change
// the object, so several threads can run them at the same time. The shapes
// belong to the scene and must outlive the accelerator.
class Accelerator
{
private:
    // non copyable
    Accelerator(const Accelerator& rhs);
    Accelerator& operator=(const Accelerator& rhs);

protected:
    // A shape and its position in the scene, used to break ties
    struct Item
    {
        AHittable* object;
        int order;
    };

    // closest hit found so far by a query
    struct Closest
    {
        HitRecord& rec;
        int order; // of the shape hit, negative while there is no hit

        Closest(HitRecord& rec) : rec(rec), order(-1) {}
        bool found() const { return order >= 0; }
    };

    Accelerator() {}

    // tests one shape and keeps its hit if it is the best one
    static void test_closest(const Item& item, const Ray3f& ray, const Range& rng, Closest& best);

    // true if this shape is hit before max_dist
    static bool test_occluder(const Item& item, const Ray3f& ray, const Range& rng, float max_dist);

public:
    virtual ~Accelerator() {}

    // organises the shapes, replacing any previous ones
    virtual void build(const std::list<AHittable*>& hittables) = 0;

    // on a hit, fills rec (including rec.hittable) and returns true
    virtual bool closest(const Ray3f& ray, const Range& rng, HitRecord& rec) const = 0;

    virtual bool occluded(const Ray3f& ray, const Range& rng, float max_dist) const = 0;
};

#endif
