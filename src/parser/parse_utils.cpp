// Strict readers: nothing is left uninitialised or silently ignored
#include <cctype>
#include <stdexcept>
#include "miniRT.hpp"

// reads one number, which must be followed by a blank or the end of the line
float	read_float(std::stringstream& ss)
{
	float	value;

	ss >> value;
	if (ss.fail())
		throw std::runtime_error("Missing or invalid number");
	if (!ss.eof() && !std::isspace(ss.peek()))
		throw std::runtime_error("Unexpected character after a number");
	return (value);
}

void	require(bool condition, const char* message)
{
	if (!condition)
		throw std::runtime_error(message);
}

// true if there is nothing but blanks left on the line
bool	at_line_end(std::stringstream& ss)
{
	if (!ss.eof())
		ss >> std::ws;
	return (ss.eof());
}
