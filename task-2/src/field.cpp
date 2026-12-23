#include "field.h"

#include <algorithm>
#include <stdexcept>

static int wrap(int value, int size) {
    return ((value % size) + size) % size;
}

Field::Field(int width, int height) : width_(width), height_(height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("размеры поля должны быть положительными");
    }
    cells_.assign(width * height, 0);
}

int Field::index(int x, int y) const {
    return wrap(y, height_) * width_ + wrap(x, width_);
}

bool Field::isAlive(int x, int y) const {
    return cells_[index(x, y)] == 1;
}

void Field::setAlive(int x, int y, bool alive) {
    cells_[index(x, y)] = alive ? 1 : 0;
}

int Field::countNeighbors(int x, int y) const {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue; //сама клетка не сосед себе
            if (isAlive(x + dx, y + dy)) ++count;
        }
    }
    return count;
}

Field Field::next(const Rule& rule) const {
    Field result(width_, height_);
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            bool alive = rule.nextState(isAlive(x, y), countNeighbors(x, y));
            result.setAlive(x, y, alive);
        }
    }
    return result;
}

bool Field::operator==(const Field& other) const {
    return width_ == other.width_ && height_ == other.height_ && cells_ == other.cells_;
}
