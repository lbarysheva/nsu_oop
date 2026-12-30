#include "life_file.h"

#include <fstream>
#include <sstream>

static const int MAX_SIDE = 5000;

struct Cell {
    int x;
    int y;
};

struct FileData {
    std::string name;
    Rule rule;
    int width = DEFAULT_WIDTH;
    int height = DEFAULT_HEIGHT;
    bool hasName = false;
    bool hasRule = false;
    bool hasSize = false;
    std::vector<Cell> cells;
    std::vector<std::string> warnings;
};

// первая строка обязана быть заголовком
static void readHeader(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) {
        throw LifeFileError("файл пуст");
    }
    if (line != "#Life 1.06") {
        throw LifeFileError("первая строка должна быть '#Life 1.06', а найдено '" + line + "'");
    }
}

// всё, что идёт после "#X " (без пробелов в начале)
static std::string valueOf(const std::string& text) {
    size_t start = text.find_first_not_of(' ', 2);
    return start == std::string::npos ? "" : text.substr(start);
}

// строка вида "#N имя"
static void parseName(const std::string& text, FileData& data) {
    if (data.hasName) {
        data.warnings.push_back("имя вселенной задано повторно, используется последнее");
    }
    data.name = valueOf(text);
    data.hasName = true;
}

// строка вида "#R B3/S23"
static void parseRule(const std::string& text, FileData& data) {
    if (data.hasRule) {
        data.warnings.push_back("правило задано повторно, используется последнее");
    }
    try {
        data.rule = Rule::parse(text.substr(2));
    } catch (const std::invalid_argument& e) {
        throw LifeFileError(std::string("неверное правило перехода: ") + e.what());
    }
    data.hasRule = true;
}

// строка вида "#S 40 20"
static void parseSize(const std::string& text, FileData& data) {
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
    data.width = w;
    data.height = h;
    data.hasSize = true;
}

// живая клетка
static void parseCell(const std::string& text, FileData& data) {
    std::istringstream numbers(text);
    std::string extra;
    Cell cell;
    if (!(numbers >> cell.x >> cell.y) || (numbers >> extra)) {
        throw LifeFileError("ожидались две целые координаты 'x y', а найдено '" + text + "'");
    }
    data.cells.push_back(cell);
}

// одна непустая строка файла
static void parseLine(const std::string& text, FileData& data) {
    if (text[0] != '#') {
        parseCell(text, data);
        return;
    }
    char kind = text.size() >= 2 ? text[1] : ' ';
    if (kind == 'N') {
        parseName(text, data);
    } else if (kind == 'R') {
        parseRule(text, data);
    } else if (kind == 'S') {
        parseSize(text, data);
    }
}


static void addMissingWarnings(FileData& data) {
    if (!data.hasName) {
        data.name = "вселенная";
        data.warnings.push_back("в файле нет имени вселенной (#N), использовано '" + data.name + "'");
    }
    if (!data.hasRule) {
        data.warnings.push_back("в файле нет правила перехода (#R), использовано классическое " + data.rule.toString());
    }
    if (!data.hasSize) {
        data.warnings.push_back("в файле нет размера поля (#S), использовано " + std::to_string(data.width) + "x" + std::to_string(data.height));
    }
}


static Universe buildUniverse(FileData& data) {
    Field field(data.width, data.height);
    for (const Cell& c : data.cells) {
        if (field.isAlive(c.x, c.y)) {
            data.warnings.push_back("живая клетка (" + std::to_string(c.x) + ", " + std::to_string(c.y) + ") указана повторно");
        }
        field.setAlive(c.x, c.y);
    }
    return Universe(data.name, data.rule, field);
}

LoadedUniverse readLife(std::istream& in) {
    readHeader(in);
    
    FileData data;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) {
            parseLine(line, data);
        }
    }

    addMissingWarnings(data);
    Universe universe = buildUniverse(data);
    return LoadedUniverse{universe, data.warnings};
}

LoadedUniverse loadLife(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw LifeFileError("не удалось открыть файл '" + path + "' для чтения");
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
