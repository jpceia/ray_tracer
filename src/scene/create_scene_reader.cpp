#include "scene/SceneReader.hpp"
#include "scene/RtSceneReader.hpp"
#include "scene/JsonSceneReader.hpp"

SceneReader* create_scene_reader(const std::string& fname)
{
    std::string::size_type dot = fname.find_last_of('.');
    std::string extension = dot == std::string::npos ? "" : fname.substr(dot);

    if (extension == ".rt")
        return new RtSceneReader();
    if (extension == ".json")
        return new JsonSceneReader();
    return NULL;
}
