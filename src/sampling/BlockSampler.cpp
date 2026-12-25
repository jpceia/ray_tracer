#include <algorithm>
#include "sampling/BlockSampler.hpp"
#include "task/DrawRowTask.hpp"

void BlockSampler::render(Scenario& scenario, int threads)
{
    const int width = scenario.getWidth();
    const int height = scenario.getHeight();
    std::vector<Task*> tasks;

    int N = 2 * 2;
    float epsilon = 1e-4;

    // Draw thumbnail ( skipping N pixels for each step )
    std::vector<int> columns;
    for (int j = 0; j < width; j += N)
        columns.push_back(j);
    for (int i = 0; i < height; i += N)
        tasks.push_back(new DrawRowTask(scenario, i, columns, 1));
    run_tasks(tasks, threads);

    // Draw full image
    for (int i = 0; i < height; ++i)
    {
        columns.clear();
        for (int j = 0; j < width; ++j)
        {
            int i0 = (i / N) * N;
            int i1 = i0 + N;
            int j0 = (j / N) * N;
            int j1 = j0 + N;
            
            // the last blocks have no sample beyond them: reuse the last one
            int i2 = std::min(i1, ((height - 1) / N) * N);
            int j2 = std::min(j1, ((width - 1) / N) * N);

            vec3f c0 = scenario.getPixel(i0, j0);
            vec3f c1 = scenario.getPixel(i0, j2);
            vec3f c2 = scenario.getPixel(i2, j0);
            vec3f c3 = scenario.getPixel(i2, j2);
            
            // largest colour difference along the four edges of the block
            float grad = std::max(
                std::max((c0 - c1).lengthSquared(), (c2 - c3).lengthSquared()),
                std::max((c0 - c2).lengthSquared(), (c1 - c3).lengthSquared()));
            bool sampled = (i == i0 && j == j0);
            if (grad > epsilon && !sampled) // recalculate
                columns.push_back(j);
            else // interpolate
            {
                vec3f color;
                color += c0 * (i1 - i) * (j1 - j);
                color += c1 * (i1 - i) * (j - j0);
                color += c2 * (i - i0) * (j1 - j);
                color += c3 * (i - i0) * (j - j0);
                color /= (N * N);
                scenario.setPixel(i, j, color);
            }
        }
        if (!columns.empty())
            tasks.push_back(new DrawRowTask(scenario, i, columns, 1));
    }

    run_tasks(tasks, threads);
}
