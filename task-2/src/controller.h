#ifndef LIFE_CONTROLLER_H
#define LIFE_CONTROLLER_H

#include <iosfwd>
#include "options.h"
#include "universe.h"

class Controller {
public:
    Controller(std::istream& in, std::ostream& out, std::ostream& err);
    void init(int argc, const char* const* argv);
    void run();

private:
    enum class Mode { Help, Offline, Interactive };
    std::istream& in_;
    std::ostream& out_;
    std::ostream& err_;
    Options options_;
    Universe universe_;
    Mode mode_ = Mode::Interactive;

    Universe loadWithWarnings(const std::string& path);
    void runOffline();
    void runInteractive();
};

#endif //LIFE_CONTROLLER_H
