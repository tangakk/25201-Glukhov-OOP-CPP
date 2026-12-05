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
    uint32_t file_size;
    uint16_t audio_format;
    uint16_t num_channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;
    uint32_t dat_size;
};

class WavReader: public Reader {

private:
    WavHeader header;
    ifstream *f;
    uint32_t data_offset;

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
