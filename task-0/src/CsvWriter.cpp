#include "CsvWriter.h"
#include <fstream>
#include <iomanip>
#include <iostream>

CsvWriter::CsvWriter(const string& filename, char separator) {
    this->separator = separator;
    open(filename);
}

bool CsvWriter::open(const string& filename) {
    close();
    outputFile.open(filename);
    if (!outputFile.is_open()) {
        cerr << "error: can not open " << filename << endl;
        return false;
    }
    return true;
}

void CsvWriter::close() {
    if (outputFile.is_open()) {
        outputFile.close();
    }
}

void CsvWriter::write(const vector<vector<string>>& rows) {
    if (!outputFile.is_open()) {
        cerr << "error: can not open " << endl;
        return;
    }

    for (const auto& row : rows) {
        for (size_t i = 0; i < row.size(); i++) {
            outputFile << row[i];
            if (i + 1 < row.size()) {
                outputFile << separator;
            }
        }
        outputFile << "\n";
    }
}
