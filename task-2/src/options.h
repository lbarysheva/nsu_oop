#pragma once

#include <iosfwd>
#include <stdexcept>
#include <string>

//ошибка в аргументах командной строки
class UsageError : public std::runtime_error {
public:
    explicit UsageError(const std::string& message) : std::runtime_error(message) {}
};

struct Options {
    std::string inputFile; // пустая строка не задан
    std::string outputFile; // -o / --output, пустая строка не задан
    int iterations = -1; // -i --iterations, -1 не задано
    bool help = false; // -h --help

    // оффлайн-режим заданы и входной файл и число итераций и выходной файл
    bool isOffline() const { return !inputFile.empty() && iterations >= 0 && !outputFile.empty(); }
};

Options parseArguments(int argc, const char* const* argv);

void printUsage(std::ostream& out);
