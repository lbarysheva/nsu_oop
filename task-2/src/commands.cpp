#include "commands.h"

#include <sstream>
#include <cctype>

#include "life_file.h"
#include "parse_number.h"


Tick::Tick(int count) : count_(count) {}

Dump::Dump(const std::string& filename) : filename_(filename) {}

InvalidCommand::InvalidCommand(const std::string& message)
    : message_(message) {}

bool Tick::exec(Universe& universe, ConsoleView& view) {
    universe.tick(count_);
    view.showUniverse(universe);
    return true;
}

bool Dump::exec(Universe& universe, ConsoleView& view) {
    try {
        saveLife(filename_, universe);
        view.showMessage("вселенная сохранена в '" + filename_ + "'");
    }
    catch (const LifeFileError& e) {
        view.showMessage(std::string("ошибка: ") + e.what());
    }

    return true;
}

bool Help::exec(Universe&, ConsoleView& view) {
    view.showHelp();
    return true;
}

bool Exit::exec(Universe&, ConsoleView&) {
    return false;
}

bool EmptyCommand::exec(Universe&, ConsoleView&) {
    return true;
}

bool InvalidCommand::exec(Universe&, ConsoleView& view) {
    view.showError(message_);
    return true;
}


static Command* parseTick(std::istream& args) {
    int count = 1;
    std::string text;

    if (args >> text) {
        if (!parseNumber(text, count) || count == 0) {
            return new InvalidCommand(
                "число итераций должно быть целым положительным"
            );
        }

        std::string extra;

        if (args >> extra) {
            return new InvalidCommand("лишний аргумент");
        }
    }

    return new Tick(count);
}

static Command* parseDump(std::istream& args) {
    std::string filename;

    std::getline(args >> std::ws, filename);

    while (!filename.empty() && std::isspace(static_cast<unsigned char>(filename.back()))) {
        filename.pop_back();
    }

    if (filename.empty()) {
        return new InvalidCommand("укажите имя файла");
    }

    return new Dump(filename);
}


Command* parseCommand(const std::string& line) {
    std::istringstream args(line);
    std::string word;

    if (!(args >> word)) {
        return new EmptyCommand();
    }

    if (word == "exit") {
        return new Exit();
    }
    else if (word == "help") {
        return new Help();
    }
    else if (word == "tick" || word == "t") {
        return parseTick(args);
    }
    else if (word == "dump") {
        return parseDump(args);
    }
    else {
        return new InvalidCommand(
            "неизвестная команда '" + word + "'"
        );
    }
}

