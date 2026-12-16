#ifndef CPP_FILEREADER_H
#define CPP_FILEREADER_H

#include <fstream>
#include <string>

using std::string;
using std::ifstream;

class FileReader {
private:
    string filename;
    ifstream *f;
    char line_delimiter;

public:
    FileReader(const string &filename, char line_delimiter = '\n');

    // open file
    void open();

    // get next string
    string next();

    // returns false if there's no more data to read
    bool hasNext();

    // close file
    void close();
};

#endif //CPP_FILEREADER_H
