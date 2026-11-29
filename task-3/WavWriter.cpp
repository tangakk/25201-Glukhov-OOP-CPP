//
// Created by tangakk on 29.11.2026.
//

#include "WavWriter.h"

using std::runtime_error;

namespace {
    void write16(std::ofstream& file, uint16_t value) {
        uint8_t bytes[2];

        bytes[0] = value & 0xFF;
        bytes[1] = (value >> 8) & 0xFF;

        file.write(reinterpret_cast<const char*>(bytes), 2);
    }

    void write32(std::ofstream& file, uint32_t value) {
        uint8_t bytes[4];

        bytes[0] = value & 0xFF;
        bytes[1] = (value >> 8) & 0xFF;
        bytes[2] = (value >> 16) & 0xFF;
        bytes[3] = (value >> 24) & 0xFF;

        file.write(reinterpret_cast<const char*>(bytes), 4);
    }
}

WavWriter::WavWriter(const string &filename, const WavHeader &header) {
    this->f = new ofstream(filename);
    if (!this->f->is_open()) {
        throw runtime_error("Could not open file for writing");
    }

    this->f->write("RIFF", 4);
    write32(*this->f, header.fileSize);
    this->f->write("WAVEfmt ", 8);
    write32(*this->f, 16);
    write16(*this->f, header.audioFormat);
    write16(*this->f, header.numChannels);
    write32(*this->f, header.sampleRate);
    write32(*this->f, header.byteRate);
    write16(*this->f, header.blockAlign);
    write16(*this->f, header.bitsPerSample);
    this->f->write("data", 4);
    write32(*this->f, header.dataSize);
}

void WavWriter::write_sample(uint32_t sample) {
    write32(*this->f, sample);
}

void WavWriter::close() {
    this->f->close();
    delete this->f;
}
