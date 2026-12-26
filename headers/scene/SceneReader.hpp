#ifndef SCENEREADER_HPP
# define SCENEREADER_HPP

# include <string>
# include "Scenario.hpp"

// Fills a scenario from a file. One derived class per format; .json is the
// only one for now.
class SceneReader
{
private:
    // non copyable
    SceneReader(const SceneReader& rhs);
    SceneReader& operator=(const SceneReader& rhs);

protected:
    SceneReader() {}

public:
    virtual ~SceneReader() {}

    // throws std::runtime_error, saying where the problem is
    virtual void read(Scenario& scenario, const std::string& fname) const = 0;
};

// The reader for the extension of the file, owned by the caller, or NULL
SceneReader* create_scene_reader(const std::string& fname);

#endif
