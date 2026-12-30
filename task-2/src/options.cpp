#include "options.h"

#include <iostream>

#include "parse_number.h"

static int parseIterations(const std::string& text) {
    int count = 0;
    if (!parseNumber(text, count)) {
        throw UsageError("число итераций должно быть неотрицательным целым (до 999999999), а получено '" + text + "'");
    }
    return count;
}

Options parseArguments(int argc, const char* const* argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            options.help = true;
        }
        else if (arg == "-i" || arg == "-o") {
            if (i + 1 >= argc){
                throw UsageError("после " + arg + " нужно указать значение");
            }
            std::string value = argv[++i];  //значение след аргумент
            if (arg == "-i") {
                options.iterations = parseIterations(value);
            }
            else {
                options.outputFile = value;
            }
        }
        else if (arg.compare(0, 13, "--iterations=") == 0) {
            options.iterations = parseIterations(arg.substr(13));
        }
        else if (arg.compare(0, 9, "--output=") == 0) {
            options.outputFile = arg.substr(9);
            if (options.outputFile.empty()) throw UsageError("после --output= нужно указать имя файла");
        }
        else if (arg[0] == '-') {
            throw UsageError("неизвестный параметр '" + arg + "'");
        }
        else {
            if (!options.inputFile.empty()) {
                throw UsageError("входной файл указан дважды: '" + options.inputFile + "' и '" + arg + "'");
            }
            options.inputFile = arg;
        }
    }

    // оффлайн-параметры нужны только все вместе
    if (!options.help) {
        bool anyOffline = options.iterations >= 0 || !options.outputFile.empty();
        if (anyOffline && !options.isOffline()) {
            throw UsageError("для оффлайн-режима нужны все три вещи: входной файл, -i и -o");
        }
    }
    return options;
}

void printUsage(std::ostream& out) {
    out << "Игра «Жизнь»\n"
           "\n"
           "Запуск:\n"
           " life встроенная вселенная, интерактивный режим\n"
           " life <файл> вселенная из файла, интерактивный режим\n"
           " life <файл> -i N -o <выход> оффлайн: N итераций и сохранение результата\n"
           " life <файл> --iterations=N --output=<выход>\n"
           " life -h | --help эта справка\n";
}