#include "controller.h"
#include <iostream>
#include "game.h"
#include "life_file.h"

Controller::Controller(std::istream& in, std::ostream& out, std::ostream& err)
    : in_(in), out_(out), err_(err), universe_(Universe::createDefault()) {}

void Controller::init(int argc, const char* const* argv) {
    options_ = parseArguments(argc, argv);
    if (options_.help) {
        mode_ = Mode::Help;
    }
    else if (options_.isOffline()) {
        mode_ = Mode::Offline;
        universe_ = loadWithWarnings(options_.inputFile);
    }
    else {
        mode_ = Mode::Interactive;
        universe_ = options_.inputFile.empty()
            ? Universe::createDefault() : loadWithWarnings(options_.inputFile);
    }
}

void Controller::run() {
    switch (mode_) {
    case Mode::Help: printUsage(out_); break;
    case Mode::Offline: runOffline(); break;
    case Mode::Interactive: runInteractive(); break;
    }
}

Universe Controller::loadWithWarnings(const std::string& path) {
    LoadedUniverse loaded = loadLife(path);
    for (const std::string& warning : loaded.warnings) {
        err_ << "Предупреждение: " << warning << "\n";
    }
    return loaded.universe;
}

void Controller::runOffline() {
    universe_.tick(options_.iterations);
    saveLife(options_.outputFile, universe_);
    out_ << "выполнено итераций: " << options_.iterations
         << ". результат сохранён в '" << options_.outputFile << "'.\n";
}

void Controller::runInteractive() {
    ConsoleGame game(universe_, in_, out_);
    game.run();
}

