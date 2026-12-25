#ifndef RTSCENEREADER_HPP
# define RTSCENEREADER_HPP

# include "SceneReader.hpp"

// The line based .rt format
class RtSceneReader : public SceneReader
{
public:
    void read(Scenario& scenario, const std::string& fname) const;
};

#endif
