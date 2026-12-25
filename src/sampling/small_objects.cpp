#include <algorithm>
#include <cmath>
#include "sampling/small_objects.hpp"
#include "Scenario.hpp"
#include "accel/BoundingBox.hpp"

// Screen rectangle of the box in pixels; false if any corner is not in front of
// the camera, in which case the shape is close and therefore not small
static bool project(const BoundingBox& box, const Camera& camera, int width, int height,
    float* low, float* high)
{
    float view_width = camera.getViewWidth();
    float view_height = height * view_width / width;

    for (int corner = 0; corner < 8; ++corner)
    {
        vec3f p;
        for (int axis = 0; axis < 3; ++axis)
            p[axis] = (corner >> axis) & 1 ? box.max[axis] : box.min[axis];
        vec3f d = p - camera.getPosition();
        float depth = rt::dot(d, camera.getDirection());
        if (depth <= 1e-3f)
            return false;
        float at[2];
        at[0] = (rt::dot(d, camera.getRight()) / depth / view_width + 0.5f) * width - 0.5f;
        at[1] = (rt::dot(d, camera.getUp()) / depth / view_height + 0.5f) * height - 0.5f;
        for (int k = 0; k < 2; ++k)
        {
            low[k] = corner == 0 ? at[k] : std::min(low[k], at[k]);
            high[k] = corner == 0 ? at[k] : std::max(high[k], at[k]);
        }
    }
    return true;
}

void mark_small_objects(const Scenario& scenario, float min_size, std::vector<char>& mask)
{
    const int width = scenario.getWidth();
    const int height = scenario.getHeight();
    const std::list<AHittable*>& shapes = scenario.getHittables();

    for (std::list<AHittable*>::const_iterator it = shapes.begin(); it != shapes.end(); ++it)
    {
        const BoundingBox* box = (*it)->bounds();
        float low[2], high[2];
        if (box == NULL || !project(*box, scenario.getCamera(), width, height, low, high))
            continue;
        if (std::min(high[0] - low[0], high[1] - low[1]) >= min_size)
            continue;
        if (high[0] < 0 || high[1] < 0 || low[0] > width - 1 || low[1] > height - 1)
            continue;
        int j0 = static_cast<int>(std::max(low[0] - 1, 0.0f));
        int j1 = static_cast<int>(std::min(high[0] + 1, width - 1.0f));
        int i0 = static_cast<int>(std::max(low[1] - 1, 0.0f));
        int i1 = static_cast<int>(std::min(high[1] + 1, height - 1.0f));
        for (int i = i0; i <= i1; ++i)
            std::fill(mask.begin() + i * width + j0, mask.begin() + i * width + j1 + 1, 1);
    }
}
