#include <limits>
#include "test.hpp"

TEST(colour_components_are_clamped_to_bytes)
{
    CHECK(to_byte(-1.0f) == 0);
    CHECK(to_byte(0.0f) == 0);
    CHECK(to_byte(1.0f) == 255);
    CHECK(to_byte(7.0f) == 255);
    CHECK(to_byte(std::numeric_limits<float>::quiet_NaN()) == 0);
}
