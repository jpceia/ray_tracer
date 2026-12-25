#ifndef SMALL_OBJECTS_HPP
# define SMALL_OBJECTS_HPP

# include <vector>

class Scenario;

// Sets mask[i * width + j] for the pixels covered by shapes whose box, projected
// on the screen, is narrower than min_size: those could fall between samples
void mark_small_objects(const Scenario& scenario, float min_size, std::vector<char>& mask);

#endif
