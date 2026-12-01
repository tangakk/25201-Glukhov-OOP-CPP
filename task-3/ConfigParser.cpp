//
// Created by tangakk on 30.11.2026.
//

#include "ConfigParser.h"

#include <sstream>
#include <array>

using std::istringstream;
using std::runtime_error;
using std::make_unique;
using std::stoi;
using std::array;

using ParseCommand = ParserResult (*)(istringstream &);

struct ConverterInfo {
    const string name;
    const string syntax;
    const string description;
    ParseCommand parse;
};

namespace {
    ParserResult parseMute(std::istringstream &ss) {
        ParserResult result;
        ConverterParams params;
        int start, end;

        if (!(ss >> start >> end)) {
            throw runtime_error("Parsing error");
        }

        params.start = start;
        params.end = end;

        MuteConverterFactory factory;
        result.converter = factory.createConverter(params);
        return result;
    }

    ParserResult parseMix(std::istringstream &ss) {
        ParserResult result;
        ConverterParams params;
        string input2;
        int start, end;

        if (!(ss >> input2) || input2.empty() || input2[0] != '$') {
            throw runtime_error("Parsing error");
        }

        result.input2_index = stoi(input2.substr(1)) - 1;

        if (!(ss >> start >> end)) {
            throw runtime_error("Parsing error");
        }

        params.start = start;
        params.end = end;

        MixConverterFactory factory;
        result.converter = factory.createConverter(params);
        return result;
    }

    ParserResult parseEcho(std::istringstream &ss) {
        ParserResult result;
        ConverterParams params;
        int start, end;
        float delay, decay;

        if (!(ss>>start >> end >> delay >> decay)) {
            throw runtime_error("Parsing error");
        }
        params.start = start;
        params.end = end;
        params.extra1 = delay;
        params.extra2 = decay;

        EchoConverterFactory factory;
        result.converter = factory.createConverter(params);
        return result;
    }

    ParserResult parseReplace(std::istringstream &ss) {
        ParserResult result;
        ConverterParams params;
        string input2;
        int start, end;

        if (!(ss >> input2) || input2.empty() || input2[0] != '$') {
            throw runtime_error("Parsing error");
        }

        result.input2_index = stoi(input2.substr(1)) - 1;

        if (!(ss >> start >> end)) {
            throw runtime_error("Parsing error");
        }

        params.start = start;
        params.end = end;

        ReplaceConverterFactory factory;
        result.converter = factory.createConverter(params);
        return result;
    }

    ParserResult parseMultiply(std::istringstream &ss) {
        ParserResult result;
        ConverterParams params;
        int start, end;
        float factor;

        if (!(ss >> start >> end >> factor)) {
            throw runtime_error("Parsing error");
        }

        params.start = start;
        params.end = end;
        params.extra1 = factor;

        MultiplyConverterFactory factory;
        result.converter = factory.createConverter(params);
        return result;
    }
}

const array<ConverterInfo, 5> commands{
    {
        {"mute", "mute <start> <end>", "Replace the range with silence", parseMute},
        {"mix", "mix <$input2> <start=0>", "Mix inputs starting from position, default 0", parseMix},
        {"echo", "echo <start> <end> <delay> <decay>", "Create echo", parseEcho},
        {"replace", "replace <$input2> <start> <end>", "Replace the range with another input", parseReplace},
        {"multiply", "multiply <start> <end> <factor>", "Multiply the range by a factor", parseMultiply}
    }
};

ParserResult ConfigParser::parse(string s) {
    istringstream ss(s);
    string c;

    ParserResult result;
    if (!(ss >> c)) {
        result.is_comment = true;
        return result;
    }
    unique_ptr<ConverterFactory> factory;
    ConverterParams params;

    if (c[0] == '#') {
        result.is_comment = true;
        return result;
    }

    for (const auto &command: commands) {
        if (c == command.name) {
            return command.parse(ss);
        }
    }

    throw runtime_error("Unknown converter: " + c);
}

string ConfigParser::getHelpString() {
    string res = "Available converters:\n";
    for (const auto &command: commands) {
        res+="  ";
        res+=command.syntax;
        res+="\n    ";
        res+=command.description;
        res+="\n\n";
    }
    return res;
}
