#include "FileReader.h"
#include <iostream>

FileReader::FileReader(const string& filename) {
    open(filename);
}

bool FileReader::open(const string& filename) {
    close();
    inputFile.open(filename);
    if (!inputFile.is_open()) {
        cerr << "error: can not open " << filename << endl;
        return false;
    }
    return true;
}

void FileReader::close() {
    if (inputFile.is_open()) {
        inputFile.close();
    }
}

bool FileReader::hasNext() {
    return inputFile.is_open() && !inputFile.eof();
}

string FileReader::next() {
    string line;
    if (hasNext()) {
        getline(inputFile, line);
    }
    return line;
}

