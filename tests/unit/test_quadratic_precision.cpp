#include "test.hpp"

TEST(nearly_linear_quadratic_keeps_the_small_root)
{
    // a * t^2 - 2 t + 1 = 0 has a root close to 0.5 when a is tiny
    Deg2eqParams params;
    params.a = 1e-8f;
    params.b = -2;
    params.c = 1;
    Range rng;

    CHECK(deg2eq_solve(params, &rng));
    CHECK_NEAR(rng.min, 0.5f, 1e-5f);
}
