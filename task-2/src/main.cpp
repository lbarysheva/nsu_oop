#include <iostream>
#include "controller.h"
#include "options.h"

int main(int argc, char* argv[]) {
    try {
        Controller controller(std::cin, std::cout, std::cerr);
        controller.init(argc, argv);
        controller.run();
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
