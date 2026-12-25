#ifndef JSONSCENEREADER_HPP
# define JSONSCENEREADER_HPP

# include <map>
# include <vector>
# include "SceneReader.hpp"
# include "JsonObject.hpp"
# include "hittable/AHittable.hpp"

// The .json format, described in scenes/README.md
class JsonSceneReader : public SceneReader
{
private:
    typedef std::map<std::string, Material> Materials;

    // adds the named materials of an object, replacing those already known
    static void _read_materials(const picojson::value& value, const std::string& path,
        Materials& materials);
    static Material _read_material(const picojson::value& value, const std::string& path);
    static AHittable* _read_object(JsonObject& object, const Material& material);
    static void _read_scene(Scenario& scenario, const picojson::value& root,
        const std::string& directory);

public:
    void read(Scenario& scenario, const std::string& fname) const;
};

#endif
