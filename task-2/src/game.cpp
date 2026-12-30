#include "game.h"

#include <iostream>

#include "commands.h"

ConsoleGame::ConsoleGame(const Universe& universe, std::istream& in, std::ostream& out)
    : universe_(universe), in_(in), view_(out) {}

void ConsoleGame::run() {
    view_.showUniverse(universe_);
    view_.showMessage("введите команду (help - справка).");

    std::string line;
    while (true) {
        view_.showPrompt();
        if (!std::getline(in_, line)) {
            break; 
        }

        Command* command = parseCommand(line);
        bool running = command->exec(universe_, view_);

        delete command;

        if (!running) {
            break;
        }
    }
}
