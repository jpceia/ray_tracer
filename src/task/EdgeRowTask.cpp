#include "profile/Profiler.hpp"
#include "task/EdgeRowTask.hpp"

EdgeRowTask::EdgeRowTask(const EdgeDetector& detector, const vec3f* image, int width, int height,
    int i, std::vector<int>& columns) :
    _detector(detector), _image(image), _width(width), _height(height), _i(i), _columns(columns)
{
}

void EdgeRowTask::run()
{
    profile::Work work(profile::EDGES);
    _detector.find_row(_image, _width, _height, _i, _columns);
}
