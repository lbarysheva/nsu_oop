#include <iostream>

#include "game.h"
#include "life_file.h"
#include "options.h"

// читает файл и печатает предупреждения
static Universe loadWithWarnings(const std::string& path) {
    LoadedUniverse loaded = loadLife(path);
    for (const std::string& warning : loaded.warnings) {
        std::cerr << "Предупреждение: " << warning << "\n";
    }
    return loaded.universe;
}

int main(int argc, char* argv[]) {
    try {
        Options options = parseArguments(argc, argv);

        if (options.help) {
            printUsage(std::cout);
        }
        else if (options.isOffline()) {
            LoadedUniverse loaded = loadLife(options.inputFile);
            Universe universe = loaded.universe;
            universe.tick(options.iterations);
            saveLife(options.outputFile, universe);
            std::cout << "выполнено итераций: " << options.iterations << ". результат сохранён в '" << options.outputFile << "'.\n";
        }
        else {
            Universe universe = options.inputFile.empty() ? Universe::createDefault() : loadWithWarnings(options.inputFile);
            ConsoleGame game(universe, std::cin, std::cout);
            game.run();
        }
        return 0;

    }
    catch (const UsageError& e) {
        std::cerr << "ошибка в параметрах: " << e.what() << "\n\n";
        printUsage(std::cerr);
        return 2;
    }
    catch (const std::exception& e) {
        std::cerr << "ошибка: " << e.what() << "\n";
        return 1;
    }
}