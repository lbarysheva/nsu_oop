#ifndef CPP_RULE_H
#define CPP_RULE_H

#include <string>

class Rule {
public:
    Rule(); //классическое правило B3/S23

    //разбирает строку вида "B3/S23"
    static Rule parse(const std::string& text);

    //будет ли клетка живой на следующем шаге
    bool nextState(bool alive, int neighbors) const;

    //обратно B3/S23
    std::string toString() const;

private:
    bool birth_[9]; //birth_[k] == true: при k соседях рождается клетка
    bool survival_[9]; // survival_[k] == true: при k соседях клетка выживает
};

#endif