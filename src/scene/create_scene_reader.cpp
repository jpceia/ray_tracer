#include <memory>
#include <stdexcept>
#include "scene/SceneReader.hpp"
#include "scene/JsonSceneReader.hpp"
#include "miniRT.hpp"

SceneReader* create_scene_reader(const std::string& fname)
{
    std::string::size_type dot = fname.find_last_of('.');

    if (dot != std::string::npos && fname.substr(dot) == ".json")
        return new JsonSceneReader();
    return NULL;
}

void update_scenario_from_file(Scenario& scenario, const std::string& fname)
{
    std::auto_ptr<SceneReader> reader(create_scene_reader(fname));

    if (reader.get() == NULL)
        throw std::runtime_error("The scene must be a .json file; "
            "convert .rt scenes with tools/rt2json.py");
    reader->read(scenario, fname);
}
