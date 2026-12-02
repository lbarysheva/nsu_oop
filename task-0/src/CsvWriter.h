#ifndef WORD_COUNT_CSVWRITER_H
#define WORD_COUNT_CSVWRITER_H

#include <fstream>
#include <string>
#include "WordStatistics.h"

using namespace std;

class CsvWriter {
public:
    CsvWriter(const string& filename, char separator = ',');

    bool open(const string& filename);
    void close();

    void write(const vector<vector<string>>& rows);

private:
    ofstream outputFile;
    char separator;
};

#endif //WORD_COUNT_CSVWRITER_H
