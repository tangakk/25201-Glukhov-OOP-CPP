#include "WavWriter.h"
#include "WavReader.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    string in = argv[1];
    string out = argv[2];

    WavReader reader(in);
    WavHeader header = reader.get_header();
    WavWriter writer(out, header);
    for (int i=0; i<50000; ++i) {
        uint32_t sample = reader.read_next_sample();
        writer.write_sample(sample);
    }
    reader.close();
    writer.close();
}