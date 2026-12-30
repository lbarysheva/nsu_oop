#ifndef LIFE_VIEW_H
#define LIFE_VIEW_H

#include <iosfwd>
#include <string>

#include "universe.h"

class ConsoleView {
public:
    explicit ConsoleView(std::ostream& out);

    void showPrompt();
    void showMessage(const std::string& text);
    void showUniverse(const Universe& universe);
    void showHelp();
    void showError(const std::string& message);

private:
    std::ostream& out_;
};


#endif //LIFE_VIEW_H
