#pragma once

#include <vector>

#include "rule.h"

class Field {
public:
    Field(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    bool isAlive(int x, int y) const;
    void setAlive(int x, int y, bool alive = true);

    // живых среди 8 соседей клетки
    int countNeighbors(int x, int y) const;

    // новое поле после одного шага, старое не меняется
    Field next(const Rule& rule) const;

    bool operator==(const Field& other) const;

private:
    int index(int x, int y) const;

    int width_;
    int height_;
    std::vector<char> cells_; //1 - живая, 0 -мёртвая, клетка (x, y) лежит в cells_[y * width_ + x]
};

