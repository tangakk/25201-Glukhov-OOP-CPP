//
// Created by tangakk on 30.11.2026.
//

#ifndef CPP_CONFIGPARSER_H
#define CPP_CONFIGPARSER_H
#include "Converter.h"

using std::unique_ptr;
using std::string;

struct ParserResult {
    unique_ptr<Converter> converter;
    vector<int> inputs_indices;
    bool is_comment = false;
};

class ConfigParser {
public:
    static ParserResult parse(string s);
    static string getHelpString();
};


#endif //CPP_CONFIGPARSER_H
