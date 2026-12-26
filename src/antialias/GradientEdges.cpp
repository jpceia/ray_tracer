#include "antialias/GradientEdges.hpp"

GradientEdges::GradientEdges(float threshold) : _threshold(threshold)
{
}

void GradientEdges::find_row(const vec3f* image, int width, int height, int i,
    std::vector<int>& columns) const
{
    const vec3f* row = image + i * width;
    // on the borders the difference is one sided
    const int up = i > 0 ? -width : 0;
    const int down = i < height - 1 ? width : 0;
    const float span_y = i > 0 && i < height - 1 ? 2.0f : 1.0f;

    for (int j = 0; j < width; ++j)
    {
        const int left = j > 0 ? -1 : 0;
        const int right = j < width - 1 ? 1 : 0;
        const vec3f dx = (row[j + right] - row[j + left]) / static_cast<float>(right - left);
        const vec3f dy = (row[j + down] - row[j + up]) / span_y;
        if (dx.lengthSquared() + dy.lengthSquared() > _threshold)
            columns.push_back(j);
    }
}
