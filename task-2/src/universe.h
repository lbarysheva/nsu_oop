#ifndef CPP_UNIVERSE_H
#define CPP_UNIVERSE_H

#include <string>

#include "field.h"
#include "rule.h"

// имя + правило + поле + номер текущей итерации.
class Universe {
public:
    Universe(const std::string& name, const Rule& rule, const Field& field);

    const std::string& name() const { return name_; }
    const Rule& rule() const { return rule_; }
    const Field& field() const { return field_; }
    int generation() const { return generation_; }
    static Universe createDefault();

    // делает count шагов (по умолчанию один)
    void tick(int count = 1);

private:
    std::string name_;
    Rule rule_;
    Field field_;
    int generation_ = 0;
};

#endif
