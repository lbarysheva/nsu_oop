#include "life_file.h"

#include <cctype>
#include <fstream>
#include <sstream>

static const int MAX_SIDE = 5000;

struct Cell {
    int x;
    int y;
};


LoadedUniverse readLife(std::istream& in) {
    std::vector<std::string> warnings;
    std::string line;

    // 1 строка обязана быть заголовком
    if (!std::getline(in, line)) {
        throw LifeFileError("файл пуст");
    }
    if (line != "#Life 1.06") {
        throw LifeFileError("первая строка должна быть '#Life 1.06");
    }

    bool hasName = false;
    bool hasRule = false;
    bool hasSize = false;

    std::string name;
    Rule rule;

    int width = DEFAULT_WIDTH;
    int height = DEFAULT_HEIGHT;

    std::vector<Cell> cells;

    while (std::getline(in, line)) {
        std::string text = line;
        if (text.empty()){
            continue;
        }

        if (text[0] == '#') {
            char kind = text.size() >= 2 ? text[1] : ' ';
            if (kind == 'N') {
                if (hasName){
                    warnings.push_back("имя вселенной задано повторно, используется последнее");
                }
                name = text.substr(2);
                hasName = true;
            }
            else if (kind == 'R') {
                if (hasRule){
                    warnings.push_back("правило задано повторно, используется последнее");
                }
                try {
                    rule = Rule::parse(text.substr(2));
                } catch (const std::invalid_argument& e) {
                    throw LifeFileError(std::string("неверное правило перехода: ") + e.what());
                }
                hasRule = true;
            }
            else if (kind == 'S') {
                std::istringstream numbers(text.substr(2));
                std::string extra;

                int w = 0;
                int h = 0;

                if (!(numbers >> w >> h) || (numbers >> extra)) {
                    throw LifeFileError("после #S ожидаются два целых числа: ширина и высота");
                }
                if (w <= 0 || h <= 0 || w > MAX_SIDE || h > MAX_SIDE) {
                    throw LifeFileError("размер поля должен быть от 1 до " + std::to_string(MAX_SIDE) + " по каждой стороне");
                }
                width = w;
                height = h;
                hasSize = true;
            }

            continue;
        }

        std::istringstream numbers(text);
        std::string extra;
        Cell cell;

        if (!(numbers >> cell.x >> cell.y) || (numbers >> extra)) {
            throw LifeFileError("ожидались две целые координаты 'x y', а найдено '" + text + "'");
        }
        cells.push_back(cell);
    }

    if (!hasName) {
        name = "вселенная";
        warnings.push_back("в файле нет имени вселенной (#N), использовано ");
    }
    if (!hasRule) {
        warnings.push_back("в файле нет правила перехода (#R), использовано классическое " + rule.toString());
    }
    if (!hasSize) {
        warnings.push_back("в файле нет размера поля (#S), использовано " + std::to_string(width) + "x" + std::to_string(height));
    }

    //живые клетки.
    Field field(width, height);

    for (const Cell& c : cells) {
        if (field.isAlive(c.x, c.y)) {
            warnings.push_back("живая клетка (" + std::to_string(c.x) + ", " + std::to_string(c.y) + ") указана повторно");
        }
        field.setAlive(c.x, c.y);
    }

    return LoadedUniverse{Universe(name, rule, field), warnings};
}

LoadedUniverse loadLife(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw LifeFileError("не удалось открыть файл ");
    }
    LoadedUniverse loaded = readLife(file);
    file.close();
    return loaded;
}

void writeLife(std::ostream& out, const Universe& universe) {
    const Field& field = universe.field();
    out << "#Life 1.06\n";
    out << "#N " << universe.name() << "\n";
    out << "#R " << universe.rule().toString() << "\n";
    out << "#S " << field.width() << " " << field.height() << "\n";
    for (int y = 0; y < field.height(); ++y) {
        for (int x = 0; x < field.width(); ++x) {
            if (field.isAlive(x, y)) out << x << " " << y << "\n";
        }
    }
}

void saveLife(const std::string& path, const Universe& universe) {
    std::ofstream file(path);
    if (!file) {
        throw LifeFileError("не удалось открыть файл ");
    }
    writeLife(file, universe);
    file.close();
}
