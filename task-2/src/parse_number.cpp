#include "parse_number.h"

bool parseNumber(const std::string& text, int& number) {
    if (text.empty() || text.size() > 9) return false;
    for (char c : text) {
        if (c < '0' || c > '9') return false;
    }
    number = std::stoi(text);
    return true;
}

