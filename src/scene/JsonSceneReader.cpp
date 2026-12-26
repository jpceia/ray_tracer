#include <algorithm>
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include "scene/JsonSceneReader.hpp"
#include "relief/create_relief.hpp"
#include "raypath/SchwarzschildPath.hpp"
#include "raypath/WormholePath.hpp"
#include "scene/items.hpp"

// picojson reads nested values by recursion: a limit keeps the stack safe
static const int MAX_DEPTH = 32;

static std::string indexed(const std::string& name, std::size_t index)
{
    std::ostringstream s;
    s << name << "[" << index << "]";
    return s.str();
}

// the folder of a file, with its final '/'
static std::string directory_of(const std::string& fname)
{
    std::string::size_type slash = fname.find_last_of('/');
    return slash == std::string::npos ? "" : fname.substr(0, slash + 1);
}

static std::string resolve(const std::string& directory, const std::string& name)
{
    return !name.empty() && name[0] == '/' ? name : directory + name;
}

static void check_depth(const std::string& text)
{
    int depth = 0;
    bool quoted = false;

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        char c = text[i];
        if (quoted)
        {
            if (c == '\\')
                ++i;
            else if (c == '"')
                quoted = false;
        }
        else if (c == '"')
            quoted = true;
        else if (c == '{' || c == '[')
            require(++depth <= MAX_DEPTH, "Too many nested values");
        else if (c == '}' || c == ']')
            --depth;
    }
}

static picojson::value load_json(const std::string& fname)
{
    std::ifstream file(fname.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error opening file: " + fname);
    const std::string text((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    check_depth(text);

    picojson::value root;
    std::string error;
    const char* begin = text.c_str();
    const char* end = begin + text.size();
    const char* rest = picojson::parse(root, begin, end, &error);
    require(error.empty(), error.c_str());
    for (; rest != end; ++rest)
        require(*rest == ' ' || *rest == '\t' || *rest == '\r' || *rest == '\n',
            "Unexpected text after the end of the scene");
    return root;
}

Material JsonSceneReader::_read_material(const picojson::value& value, const std::string& path,
    Scenario& scenario, const std::string& directory)
{
    JsonObject fields(value, path);
    Material material;

    if (fields.has("texture"))
    {
        JsonObject texture(fields.value("texture"), fields.path("texture"));
        const std::string file = resolve(directory, texture.text("file"));
        material.texture_scale = texture.number("scale", 1.0f);
        if (!(material.texture_scale > 0))
            texture.fail("scale", "must be positive");
        texture.finish();
        try
        {
            material.texture = scenario.loadTexture(file);
        }
        catch (const std::exception& e)
        {
            fields.fail("texture", e.what());
        }
    }
    if (fields.has("relief"))
    {
        JsonObject relief(fields.value("relief"), fields.path("relief"));
        const std::string file = resolve(directory, relief.text("file"));
        const std::string technique = relief.has("technique") ? relief.text("technique") : "bump";
        const float depth = relief.number("depth", 0.05f);
        const float scale = relief.number("scale", material.texture_scale);
        if (!is_relief(technique))
            relief.fail("technique", "must be one of " RELIEF_NAMES);
        if (!(depth > 0))
            relief.fail("depth", "must be positive");
        if (!(scale > 0))
            relief.fail("scale", "must be positive");
        relief.finish();
        try
        {
            material.relief = scenario.addRelief(technique, file, scale, depth);
        }
        catch (const std::exception& e)
        {
            fields.fail("relief", e.what());
        }
    }
    // the colour tints the image: white if only the image is given
    material.color = vec3f(255.0f);
    if (material.texture == NULL || fields.has("color"))
        material.color = fields.colour("color");
    material.color /= 255.0f;
    material.ambient = fields.number("ambient", material.ambient);
    material.diffusion = fields.number("diffusion", material.diffusion);
    material.specular = fields.number("specular", material.specular);
    material.shininess = fields.number("shininess", material.shininess);
    material.mirror = fields.number("mirror", material.mirror);
    material.wrinkle = fields.number("wrinkle", material.wrinkle);
    fields.finish();
    try
    {
        check_material(material);
    }
    catch (const std::exception& e)
    {
        throw std::runtime_error(path + ": " + e.what());
    }
    return material;
}

void JsonSceneReader::_read_materials(const picojson::value& value, const std::string& path,
    Materials& materials, Scenario& scenario, const std::string& directory)
{
    JsonObject names(value, path); // checks that it is an object

    const picojson::object& object = value.get<picojson::object>();
    for (picojson::object::const_iterator it = object.begin(); it != object.end(); ++it)
        materials[it->first] = _read_material(it->second, names.path(it->first), scenario, directory);
}

AHittable* JsonSceneReader::_read_object(JsonObject& object, const Material& material)
{
    const std::string type = object.text("type");

    if (type == "sphere")
    {
        SphereArgs args;
        args.center = object.vector("center");
        args.radius = object.number("radius");
        args.material = material;
        return make_sphere(args);
    }
    if (type == "plane")
    {
        PlaneArgs args;
        args.point = object.vector("point");
        args.normal = object.vector("normal");
        args.material = material;
        return make_plane(args);
    }
    if (type == "cylinder")
    {
        CylinderArgs args;
        args.base = object.vector("base");
        args.direction = object.vector("axis");
        args.radius = object.number("radius");
        args.height = object.number("height");
        args.material = material;
        return make_cylinder(args);
    }
    if (type == "cone")
    {
        ConeArgs args;
        args.base = object.vector("base");
        args.direction = object.vector("axis");
        args.radius = object.number("radius");
        args.height = object.number("height");
        args.material = material;
        return make_cone(args);
    }
    if (type == "disk")
    {
        DiskArgs args;
        args.center = object.vector("center");
        args.normal = object.vector("normal");
        args.radius = object.number("radius");
        args.material = material;
        return make_disk(args);
    }
    if (type != "triangle" && type != "parallelogram")
        object.fail("type", "Unknown object type: " + type);

    const picojson::array& list = object.array("vertices");
    if (list.size() != 3)
        object.fail("vertices", "three points were expected");
    vec3f vertex[3];
    for (std::size_t i = 0; i < 3; ++i)
    {
        picojson::object holder;
        holder["point"] = list[i];
        const picojson::value wrapped(holder);
        vertex[i] = JsonObject(wrapped, object.path(indexed("vertices", i))).vector("point");
    }
    if (type == "triangle")
    {
        TriangleArgs args;
        std::copy(vertex, vertex + 3, args.vertex);
        args.material = material;
        return make_triangle(args);
    }
    ParallelogramArgs args;
    std::copy(vertex, vertex + 3, args.vertex);
    args.material = material;
    return make_parallelogram(args);
}

// Errors of the values carry no position: it is added here
#define AT_PATH(path, statement) \
    try { statement; } \
    catch (const std::exception& e) \
    { \
        const std::string message = e.what(); \
        if (message.compare(0, (path).size(), path) == 0) \
            throw; \
        throw std::runtime_error((path) + ": " + message); \
    }

void JsonSceneReader::_read_scene(Scenario& scenario, const picojson::value& root,
    const std::string& directory)
{
    JsonObject scene(root, "");
    Materials materials;

    // shared material files first, so that the scene can replace their entries
    if (scene.has("libraries"))
    {
        const picojson::array& list = scene.array("libraries");
        for (std::size_t i = 0; i < list.size(); ++i)
        {
            const std::string path = indexed("libraries", i);
            require(list[i].is<std::string>(), (path + ": a file name was expected").c_str());
            const std::string name = list[i].get<std::string>();
            const std::string file = resolve(directory, name);
            AT_PATH(path, _read_materials(load_json(file), path, materials, scenario, directory_of(file)));
        }
    }
    if (scene.has("materials"))
        _read_materials(scene.value("materials"), "materials", materials, scenario, directory);

    if (scene.has("ambient"))
    {
        JsonObject fields(scene.value("ambient"), "ambient");
        AmbientLight light;
        light.ratio = fields.number("ratio");
        light.color = fields.colour("color");
        light.color /= 255.0f;
        fields.finish();
        AT_PATH(std::string("ambient"), scenario.setAmbientLight(make_ambient_light(light)));
    }
    if (scene.has("black_holes"))
    {
        const picojson::array& list = scene.array("black_holes");
        std::vector<BlackHole> holes;
        for (std::size_t i = 0; i < list.size(); ++i)
        {
            JsonObject fields(list[i], indexed("black_holes", i));
            BlackHole hole;
            hole.center = fields.vector("center");
            hole.radius = fields.number("radius");
            if (!(hole.radius > 0))
                fields.fail("radius", "must be positive");
            fields.finish();
            holes.push_back(hole);
        }
        if (!holes.empty())
            scenario.setRayPath(new SchwarzschildPath(holes));
    }
    if (scene.has("wormhole"))
    {
        JsonObject fields(scene.value("wormhole"), "wormhole");
        if (scene.has("black_holes"))
            scene.fail("wormhole", "cannot be combined with black holes");
        const picojson::array& mouths = fields.array("mouths");
        if (mouths.size() != 2)
            fields.fail("mouths", "must have two mouths");
        vec3f center[2];
        for (std::size_t i = 0; i < 2; ++i)
        {
            JsonObject mouth(mouths[i], indexed("wormhole.mouths", i));
            center[i] = mouth.vector("center");
            mouth.finish();
        }
        const float radius = fields.number("radius");
        if (!(radius > 0))
            fields.fail("radius", "must be positive");
        if (!((center[0] - center[1]).length() > 2 * radius))
            fields.fail("mouths", "must not overlap");
        fields.finish();
        scenario.setRayPath(new WormholePath(center[0], center[1], radius));
    }
    if (scene.has("cameras"))
    {
        const picojson::array& list = scene.array("cameras");
        for (std::size_t i = 0; i < list.size(); ++i)
        {
            const std::string path = indexed("cameras", i);
            JsonObject fields(list[i], path);
            CameraArgs args;
            const std::string name = fields.has("name") ? fields.text("name") : "";
            args.ref.position = fields.vector("position");
            args.ref.forward = fields.vector("direction");
            args.fov = fields.number("fov");
            fields.finish();
            AT_PATH(path, scenario.addCamera(name, make_camera(args)));
        }
    }
    if (scene.has("lights"))
    {
        const picojson::array& list = scene.array("lights");
        for (std::size_t i = 0; i < list.size(); ++i)
        {
            const std::string path = indexed("lights", i);
            JsonObject fields(list[i], path);
            LightArgs args;
            args.position = fields.vector("position");
            args.intensity = fields.number("intensity");
            args.color = vec3f(1.0f);
            if (fields.has("color"))
            {
                args.color = fields.colour("color");
                args.color /= 255.0f;
            }
            fields.finish();
            AT_PATH(path, scenario.addLight(make_light(args)));
        }
    }
    if (scene.has("objects"))
    {
        const picojson::array& list = scene.array("objects");
        for (std::size_t i = 0; i < list.size(); ++i)
        {
            const std::string path = indexed("objects", i);
            JsonObject fields(list[i], path);
            const picojson::value& given = fields.value("material");
            Material material;
            if (given.is<std::string>())
            {
                Materials::const_iterator it = materials.find(given.get<std::string>());
                if (it == materials.end())
                    fields.fail("material", "unknown material: " + given.get<std::string>());
                material = it->second;
            }
            else
                material = _read_material(given, fields.path("material"), scenario, directory);
            AHittable* hittable = NULL;
            AT_PATH(path, hittable = _read_object(fields, material));
            try
            {
                fields.finish();
            }
            catch (...)
            {
                delete hittable;
                throw;
            }
            scenario.addHittable(hittable);
        }
    }
    scene.finish();
}

void JsonSceneReader::read(Scenario& scenario, const std::string& fname) const
{
    const std::string directory = directory_of(fname);

    try
    {
        _read_scene(scenario, load_json(fname), directory);
    }
    catch (const std::exception& e)
    {
        throw std::runtime_error(fname + ", " + e.what());
    }
}
