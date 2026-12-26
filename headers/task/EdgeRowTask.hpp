#ifndef EDGEROWTASK_HPP
# define EDGEROWTASK_HPP

# include <vector>
# include "antialias/EdgeDetector.hpp"
# include "task/Task.hpp"

// Finds the pixels of one row to anti-alias
class EdgeRowTask : public Task
{
public:
    EdgeRowTask(const EdgeDetector& detector, const vec3f* image, int width, int height,
        int i, std::vector<int>& columns);
    void run();

private:
    const EdgeDetector& _detector;
    const vec3f* _image;
    int _width;
    int _height;
    int _i;
    std::vector<int>& _columns;
};

#endif
