#include "view.h"

#include <iostream>

ConsoleView::ConsoleView(std::ostream& out) : out_(out) {}

void ConsoleView::showPrompt() {
    out_ << "> " << std::flush;
}

void ConsoleView::showMessage(const std::string& text) {
    out_ << text << "\n";
}

void ConsoleView::showUniverse(const Universe& universe) {
    const Field& field = universe.field();

    out_ << "вселенная: " << universe.name() << "\n";
    out_ << "правило: " << universe.rule().toString() << "\n";
    out_ << "итерация: " << universe.generation() << "\n";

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

void ConsoleView::showHelp() {
    out_ << "команды:\n"
            " tick [n] (или t [n]) рассчитать n итераций (по умолчанию 1) и показать поле\n"
            " dump <filename> сохранить вселенную в файл\n"
            " help показать эту справку\n"
            " exit выйти из игры\n";
}

void ConsoleView::showError(const std::string& message) {
    out_ << "ошибка: " << message << "\n";
    showHelp();
}