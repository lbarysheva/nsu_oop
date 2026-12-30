#include "rule.h"

#include <cctype>
#include <stdexcept>

Rule::Rule() {
    for (int k = 0; k < 9; ++k) {
        birth_[k] = (k == 3);
        survival_[k] = (k == 2 || k == 3);
    }
}

//читает цифры из строки digits и отмечает их в массиве flags
static void readDigits(bool flags[9], const std::string& digits, const std::string& part) {
    for (char c : digits) {
        if (c < '0' || c > '8') {
            throw std::invalid_argument("в части " + part + " допустимы только цифры от 0 до 8");
        }
        int k = c - '0';
        if (flags[k]) {
            throw std::invalid_argument("в части " + part + " цифра " + c + " повторяется");
        }
        flags[k] = true;
    }
}

Rule Rule::parse(const std::string& text) {
    std::string s;
    for (char c : text) {
        if (!std::isspace(static_cast<unsigned char>(c))) s += c;
    }

    std::size_t slash = s.find('/');

    if (slash == std::string::npos) {
        throw std::invalid_argument("в правиле нет '/' ");
    }

    std::string left = s.substr(0, slash);
    std::string right = s.substr(slash + 1);

    if (left.empty() || left[0] != 'B') {
        throw std::invalid_argument("правило должно начинаться с B ");
    }
    if (right.empty() || right[0] != 'S') {
        throw std::invalid_argument("после '/' должна идти S ");
    }

    Rule rule;

    for (int k = 0; k < 9; ++k) {
        rule.birth_[k] = false;
        rule.survival_[k] = false;
    }

    readDigits(rule.birth_, left.substr(1), "B");
    readDigits(rule.survival_, right.substr(1), "S");

    return rule;
}

bool Rule::nextState(bool alive, int neighbors) const {
    if (alive) return survival_[neighbors];
    return birth_[neighbors];
}

std::string Rule::toString() const {
    std::string result = "B";
    for (int k = 0; k < 9; ++k) {
        if (birth_[k]) result += static_cast<char>('0' + k);
    }
    result += "/S";
    for (int k = 0; k < 9; ++k) {
        if (survival_[k]) result += static_cast<char>('0' + k);
    }
    return result;
}
