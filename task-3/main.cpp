#include "WavWriter.h"
#include "WavReader.h"
#include "ConfigParser.h"
#include "../task-0/FileReader.h"
#include <iostream>
#include <vector>
#include <bits/getopt_core.h>
#include <filesystem>

using std::vector;
using std::cout;
using std::make_unique;
using std::runtime_error;
using std::move;
using std::endl;

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    vector<WavReader> readers;
    string configFile;
    int opt;

    if (argc<2) {
        cout<<ConfigParser::getHelpString()<<endl;
        return 0;
    }

    while ((opt = getopt(argc, argv, "c:h")) != -1) {
        switch (opt) {
            case 'c':
                configFile = optarg;
                break;
            case 'h' :
                cout<<ConfigParser::getHelpString()<<endl;
                return 0;
        }
    }

    string outputFile = argv[optind];

    for (int i=optind+1;i<argc;i++) {
        readers.push_back(WavReader(argv[i]));
    }

    if (readers.empty()) {
        throw runtime_error("No input files provided");
    }

    FileReader configReader(configFile);
    configReader.open();

    WavWriter tmpWriter("tmp.wav", readers[0].get_header());
    while (readers[0].tell()!=-1) {
        tmpWriter.write(readers[0].read());
    }
    WavReader tmpReader("tmp.wav");

    while (configReader.hasNext()) {
        string s = configReader.next();
        ParserResult r=ConfigParser::parse(s);
        if (r.is_comment) continue;
        r.converter->params->inputs.push_back(make_unique<WavReader>(tmpReader));
        for (int i=0;i<r.inputs_indices.size();i++) {
            if (r.inputs_indices[i]<0 || r.inputs_indices[i]>=readers.size()) {
                throw runtime_error("Invalid input index");
            }
            r.converter->params->inputs.push_back(make_unique<WavReader>(readers[r.inputs_indices[i]]));
        }
        r.converter->params->output = make_unique<WavWriter>(tmpWriter);
        r.converter->convert();
    }

    configReader.close();
    fs::remove(outputFile);
    fs::copy_file("tmp.wav", outputFile);
    fs::remove("tmp.wav");
}
