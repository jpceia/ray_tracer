#include <cfloat>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include "scene/JsonObject.hpp"
#include "scene/colors.hpp"
#include "scene/items.hpp"

static bool to_float(const picojson::value& value, float& result)
{
    if (!value.is<double>() || std::fabs(value.get<double>()) > FLT_MAX)
        return false;
    result = static_cast<float>(value.get<double>());
    return true;
}

static bool to_vector(const picojson::value& value, vec3f& result)
{
    if (!value.is<picojson::array>() || value.get<picojson::array>().size() != 3)
        return false;
    for (std::size_t i = 0; i < 3; ++i)
        if (!to_float(value.get<picojson::array>()[i], result[i]))
            return false;
    return true;
}

JsonObject::JsonObject(const picojson::value& value, const std::string& path) :
    _object(NULL),
    _path(path)
{
    if (!value.is<picojson::object>())
        throw std::runtime_error((path.empty() ? "The scene" : path) + ": an object was expected");
    _object = &value.get<picojson::object>();
}

std::string JsonObject::path(const std::string& key) const
{
    return _path.empty() ? key : _path + "." + key;
}

void JsonObject::fail(const std::string& key, const std::string& message) const
{
    throw std::runtime_error(path(key) + ": " + message);
}

bool JsonObject::has(const std::string& key) const
{
    return _object->find(key) != _object->end();
}

const picojson::value& JsonObject::_get(const std::string& key)
{
    picojson::object::const_iterator it = _object->find(key);

    if (it == _object->end())
        fail(key, "missing");
    _used.insert(key);
    return it->second;
}

const picojson::value& JsonObject::value(const std::string& key)
{
    return _get(key);
}

const picojson::array& JsonObject::array(const std::string& key)
{
    const picojson::value& v = _get(key);

    if (!v.is<picojson::array>())
        fail(key, "a list was expected");
    return v.get<picojson::array>();
}

std::string JsonObject::text(const std::string& key)
{
    const picojson::value& v = _get(key);

    if (!v.is<std::string>())
        fail(key, "a text was expected");
    return v.get<std::string>();
}

float JsonObject::number(const std::string& key)
{
    float result = 0;

    if (!to_float(_get(key), result))
        fail(key, "a number was expected");
    return result;
}

float JsonObject::number(const std::string& key, float fallback)
{
    return has(key) ? number(key) : fallback;
}

bool JsonObject::flag(const std::string& key)
{
    if (!has(key))
        return false;
    const picojson::value& v = _get(key);
    if (!v.is<bool>())
        fail(key, "true or false was expected");
    return v.get<bool>();
}

vec3f JsonObject::vector(const std::string& key)
{
    vec3f result;

    if (!to_vector(_get(key), result))
        fail(key, "a list of three numbers was expected");
    return result;
}

vec3f JsonObject::colour(const std::string& key)
{
    const picojson::value& v = _get(key);
    vec3f rgb;

    if (v.is<std::string>())
    {
        if (!parse_colour_text(v.get<std::string>(), rgb))
            fail(key, "unknown colour: " + v.get<std::string>());
    }
    else if (!to_vector(v, rgb))
        fail(key, "a colour was expected: \"#rrggbb\", a name or [r, g, b]");
    if (rgb[0] < 0 || rgb[1] < 0 || rgb[2] < 0)
        fail(key, "Negative colour");
    return rgb;
}

void JsonObject::finish() const
{
    for (picojson::object::const_iterator it = _object->begin(); it != _object->end(); ++it)
        if (_used.find(it->first) == _used.end())
            fail(it->first, "unknown key");
}
