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
public:
    /// Create wav file with given header
    WavWriter(const string &filename, const WavHeader &header);

    /// Write sample to a file
    void write(uint32_t sample) override;

    /// Close file
    void close();
};


#endif //CPP_WAVWRITER_H
