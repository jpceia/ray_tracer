#ifndef JSONOBJECT_HPP
# define JSONOBJECT_HPP

# include <set>
# include <string>
# include <picojson.h>
# include "Vector.hpp"

// Strict access to one JSON object. It knows its path, such as objects[3], for
// the error messages, and which keys were read, to reject the unknown ones.
class JsonObject
{
private:
    const picojson::object* _object;
    std::string _path;
    std::set<std::string> _used;

    const picojson::value& _get(const std::string& key);

public:
    JsonObject(const picojson::value& value, const std::string& path);

    // throws std::runtime_error naming the path of the key
    void fail(const std::string& key, const std::string& message) const;

    bool has(const std::string& key) const;
    std::string path(const std::string& key) const;

    const picojson::value& value(const std::string& key); // required
    const picojson::array& array(const std::string& key);
    std::string text(const std::string& key);
    float number(const std::string& key);
    float number(const std::string& key, float fallback); // optional
    bool flag(const std::string& key); // optional, false if absent
    vec3f vector(const std::string& key);
    vec3f colour(const std::string& key); // 0 to 255

    // rejects the keys that were never read
    void finish() const;
};

#endif
