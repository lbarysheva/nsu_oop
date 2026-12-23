#include "game.h"

#include <cctype>
#include <iostream>
#include <sstream>

#include "life_file.h"

ConsoleGame::ConsoleGame(const Universe& universe, std::istream& in, std::ostream& out)
    : universe_(universe), in_(in), out_(out) {}

void ConsoleGame::run() {
    printUniverse();
    out_ << "введите команду (help - справка).\n";

    std::string line;
    while (true) {
        out_ << "> " << std::flush;
        if (!std::getline(in_, line)){
            break;
        }

        std::istringstream args(line);
        std::string command;

        if (!(args >> command)){
            continue; //пустая строка
        }

        if (command == "exit") {
            break;
        }
        else if (command == "help") {
            printHelp();
        }
        else if (command == "tick" || command == "t") {
            tick(args);
        }
        else if (command == "dump") {
            dump(args);
        }
        else {
            showError("неизвестная команда '" + command + "'");
        }
    }
}

void ConsoleGame::tick(std::istream& args) {
    int count = 1; //без аргумента один шаг
    std::string text;
    if (args >> text) {
        try {
            size_t pos;
            count = std::stoi(text, &pos);
            if (pos != text.size() || count <= 0) {
                showError("число итераций должно быть целым положительным");
                return;
            }
        }
        catch (const std::exception&) {
            showError("число итераций должно быть целым положительным");
            return;
        }
    }
    universe_.tick(count);
    printUniverse();
}

void ConsoleGame::dump(std::istream& args) {
    std::string filename;
    std::getline(args >> std::ws, filename); //имя файла может содержать пробелы

    while (!filename.empty() && std::isspace(static_cast<unsigned char>(filename.back()))) {
        filename.pop_back();
    }
    if (filename.empty()) {
        showError("команде dump нужно имя файла: dump <filename>");
        return;
    }
    try {
        saveLife(filename, universe_);
        out_ << "вселенная сохранена в '" << filename << "'.\n";
    } catch (const LifeFileError& e) {
        out_ << "ошибка: " << e.what() << "\n";
    }
}

void ConsoleGame::printUniverse() {
    const Field& field = universe_.field();

    out_ << "вселенная: " << universe_.name() << "\n";
    out_ << "правило: " << universe_.rule().toString() << "\n";
    out_ << "итерация: " << universe_.generation() << "\n";

    std::string border = "+" + std::string(field.width(), '-') + "+\n";
    out_ << border;

    for (int y = 0; y < field.height(); ++y) {
        out_ << '|';
        for (int x = 0; x < field.width(); ++x) {
            out_ << (field.isAlive(x, y) ? '#' : '.');
        }
        out_ << "|\n";
    }

    out_ << border;
}

void ConsoleGame::printHelp() {
    out_ << "команды:\n"
            " tick [n]  (или t [n])  рассчитать n итераций (по умолчанию 1) и показать поле\n"
            " dump <filename>  сохранить вселенную в файл\n"
            " help  показать эту справку\n"
            " exit  выйти из игры\n";
}

void ConsoleGame::showError(const std::string& message) {
    out_ << "ошибка: " << message << "\n";
    printHelp();
}
