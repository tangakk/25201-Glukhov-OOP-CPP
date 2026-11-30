#include "WavWriter.h"
#include "WavReader.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    string in = argv[1];
    string out = argv[2];

    WavReader reader(in);
    WavHeader header = reader.get_header();
    reader.seek(20);
    WavWriter writer(out, header);
    for (int i=0; i<500000; ++i) {
        uint32_t sample = reader.read();
        writer.write(sample);
    }
    reader.close();
    writer.close();
}