//
// Created by tangakk on 29.11.2026.
//

#ifndef CPP_WAVREADER_H
#define CPP_WAVREADER_H

#include <cstdint>
#include <string>
#include <fstream>
#include "ReaderWriter.h"

using std::string;
using std::ifstream;

struct WavHeader {
    uint32_t fileSize;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    uint32_t dataSize;
};

class WavReader: public Reader {

private:
    WavHeader header;
    ifstream *f;

public:

    /// Open wav file and check its header, if file is in wrong format - throw an exception
    WavReader(const string &filename);

    /// Read next sample from file
    int16_t read() override;

    /// Read sample at start of a given second
    void seek(uint32_t pos) override;

    void seek_exact(uint32_t pos) override;

    /// Tells which second reader is reading
    uint32_t tell() const override;

    uint32_t tell_exact() const override;

    /// Close file
    void close();

    /// Get header
    WavHeader get_header();

    uint32_t get_byte_rate() const override;
};


#endif //CPP_WAVREADER_H
