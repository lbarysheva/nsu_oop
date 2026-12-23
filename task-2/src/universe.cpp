#include "universe.h"
#include <vector>

Universe::Universe(const std::string& name, const Rule& rule, const Field& field)
    : name_(name), rule_(rule), field_(field) {}

void Universe::tick(int count) {
    for (int i = 0; i < count; ++i) {
        field_ = field_.next(rule_);
        ++generation_;
    }
}

Universe Universe::createDefault() {
    Field field(20, 20);
    field.setAlive(1, 0);  // планер
    field.setAlive(2, 1);
    field.setAlive(0, 2);
    field.setAlive(1, 2);
    field.setAlive(2, 2);
    return Universe("Планер", Rule(), field);
}
