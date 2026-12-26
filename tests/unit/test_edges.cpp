// The pixels chosen for anti-aliasing
#include <vector>
#include "test.hpp"
#include "antialias/GradientEdges.hpp"

static std::vector<int> row_of(const std::vector<vec3f>& image, int i)
{
    std::vector<int> columns;
    GradientEdges(1e-4f).find_row(&image[0], 4, 3, i, columns);
    return columns;
}

TEST(edges_are_found_on_both_sides_and_up_to_the_borders)
{
    std::vector<vec3f> image(12, vec3f(0.0f));
    CHECK(row_of(image, 0).empty());

    // a bright pixel in the bottom right corner
    image[11] = vec3f(1.0f);
    CHECK(row_of(image, 0).empty());
    const std::vector<int> above = row_of(image, 1);
    CHECK(above.size() == 1 && above[0] == 3);
    const std::vector<int> same = row_of(image, 2);
    CHECK(same.size() == 2 && same[0] == 2 && same[1] == 3);
}
