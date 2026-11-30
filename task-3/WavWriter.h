//
// Created by tangakk on 29.11.2026.
//

#ifndef CPP_WAVWRITER_H
#define CPP_WAVWRITER_H

#include "WavReader.h"
#include "ReaderWriter.h"

using std::ofstream;

class WavWriter : public Writer {
private:
    ofstream *f;
    WavHeader header;
    string filename;

    void writeHeader();
public:
    /// Create wav file with given header
    WavWriter(const string &filename, const WavHeader &header);

    /// Write sample to a file
    void write(int16_t sample) override;

    /// Basically just deletes everything from file except for header
    void clear();

    /// Close file
    void close();

    void seek(uint32_t pos) override;

    void seek_exact(uint32_t pos) override;
};


#endif //CPP_WAVWRITER_H
