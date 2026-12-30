#ifndef LIFE_FILE_H
#define LIFE_FILE_H

#include <iosfwd>
#include <stdexcept>
#include <string>
#include <vector>

#include "universe.h"

class LifeFileError : public std::runtime_error {
public:
    explicit LifeFileError(const std::string& message) : std::runtime_error(message) {}
};


struct LoadedUniverse {
    Universe universe;
    std::vector<std::string> warnings;
};

const int DEFAULT_WIDTH = 20;
const int DEFAULT_HEIGHT = 20;

LoadedUniverse readLife(std::istream& in);
LoadedUniverse loadLife(const std::string& path);

void writeLife(std::ostream& out, const Universe& universe);
void saveLife(const std::string& path, const Universe& universe);

#endif // LIFE_FILE_H
