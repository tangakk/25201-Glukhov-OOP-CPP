//
// Created by tangakk on 29.11.2026.
//

#include "WavWriter.h"

using std::runtime_error;

namespace {
    void write16(std::ofstream &file, uint16_t value) {
        uint8_t bytes[2];

        bytes[0] = value & 0xFF;
        bytes[1] = (value >> 8) & 0xFF;

        file.write(reinterpret_cast<const char *>(bytes), 2);
    }

    void write32(std::ofstream &file, uint32_t value) {
        uint8_t bytes[4];

        bytes[0] = value & 0xFF;
        bytes[1] = (value >> 8) & 0xFF;
        bytes[2] = (value >> 16) & 0xFF;
        bytes[3] = (value >> 24) & 0xFF;

        file.write(reinterpret_cast<const char *>(bytes), 4);
    }
}

WavWriter::WavWriter(const string &filename, const WavHeader &header) {
    this->filename = filename;
    this->header = header;

    this->clear();
}

void WavWriter::writeHeader() {
    this->f->write("RIFF", 4);
    write32(*this->f, header.file_size);
    this->f->write("WAVEfmt ", 8);
    write32(*this->f, 16);
    write16(*this->f, header.audio_format);
    write16(*this->f, header.num_channels);
    write32(*this->f, header.sample_rate);
    write32(*this->f, header.byte_rate);
    write16(*this->f, header.block_align);
    write16(*this->f, header.bits_per_sample);
    this->f->write("data", 4);
    write32(*this->f, header.dat_size);
}

void WavWriter::clear() {
    this->close();
    this->f = new ofstream(filename);
    if (!this->f->is_open()) {
        throw runtime_error("Could not open file for writing");
    }

    this->writeHeader();
}

void WavWriter::write(int16_t sample) {
    write16(*this->f, static_cast<uint16_t>(sample));
}

void WavWriter::close() {
    if (this->f!=nullptr) return;
    if (this->f->is_open()) {
        this->f->close();
        delete this->f;
    }
}

void WavWriter::seek(uint32_t pos) {
    this->f->seekp(44+pos*this->header.byte_rate);
}

void WavWriter::seek_exact(uint32_t pos) {
    this->f->seekp(pos);
}
