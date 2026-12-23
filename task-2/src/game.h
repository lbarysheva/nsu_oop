#include <iosfwd>
#include <string>

#include "universe.h"

class ConsoleGame {
public:
    ConsoleGame(const Universe& universe, std::istream& in, std::ostream& out);

    void run();

    const Universe& universe() const { return universe_; }

private:
    void printUniverse();
    void printHelp();
    void showError(const std::string& message);

    void tick(std::istream& args);
    void dump(std::istream& args);

    Universe universe_;
    std::istream& in_;
    std::ostream& out_;
};
