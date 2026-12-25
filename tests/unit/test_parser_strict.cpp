#include "test.hpp"

TEST(light_needs_an_intensity)
{
    CHECK(!parses("l 0,5,0"));
    CHECK(!parses("l 0,5,0 abc"));
}

TEST(every_value_is_checked)
{
    CHECK(!parses("sp 0,0,0"));
    CHECK(!parses("sp 0,0,0 1"));
    CHECK(!parses("sp 0,0,0 1 255,0,0 1 1 0 0 0 abc"));
    CHECK(!parses("sp 0,0,0 1 255,0,0 1 1 0 0 0 0,12"));
    CHECK(!parses("sp 0,0,0 1 255,0,0 1 1 0 0 0 0 7"));
    CHECK(!parses("sp 0 0 0 1 255,0,0"));
    CHECK(!parses("A 0.5"));
    CHECK(!parses("l 0,5,0 0.5 255,255,255 extra"));
}
