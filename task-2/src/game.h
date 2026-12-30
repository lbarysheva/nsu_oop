#include <iosfwd>

#include "universe.h"
#include "view.h"

class ConsoleGame {
public:
    ConsoleGame(const Universe& universe, std::istream& in, std::ostream& out);

    void run();

    const Universe& universe() const { return universe_; }

private:
    Universe universe_;
    std::istream& in_;
    ConsoleView view_;
};
