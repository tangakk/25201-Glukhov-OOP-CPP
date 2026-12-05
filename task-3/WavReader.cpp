//
// Created by tangakk on 29.11.2026.
//

#include "WavReader.h"

using std::runtime_error;

namespace {
    uint16_t read16(std::ifstream &file) {
        if (file.eof()) {
            return 0;
        }

        uint8_t b[2];
        file.read(reinterpret_cast<char *>(b), 2);

        return uint16_t(b[0]) |
               (uint16_t(b[1]) << 8);
    }

    uint32_t read32(std::ifstream &file) {
        if (file.eof()) {
            return 0;
        }

        uint8_t b[4];
        file.read(reinterpret_cast<char *>(b), 4);

        return uint32_t(b[0]) |
               (uint32_t(b[1]) << 8) |
               (uint32_t(b[2]) << 16) |
               (uint32_t(b[3]) << 24);
    }
}

WavReader::WavReader(const string &filename) {
    this->f = new ifstream(filename);
    if (!this->f->is_open()) {
        throw runtime_error("Could not open file: " + filename);
    }

    this->header = WavHeader();

    string s(4, '\0');
    this->f->read(s.data(), 4);
    if (s != "RIFF") {
        throw runtime_error("Wrong file format");
    }

    this->header.file_size = read32(*this->f);

    this->f->read(s.data(), 4);
    if (s != "WAVE") {
        throw runtime_error("Not a WAV file");
    }

    this->f->read(s.data(), 4);
    if (s != "fmt ") {
        throw runtime_error("FMT chunk not found");
    }

    uint32_t chunkSize = read32(*this->f);
    if (chunkSize != 16) {
        throw runtime_error("Format not supported");
    }
    this->header.audio_format = read16(*this->f);
    this->header.num_channels = read16(*this->f);
    this->header.sample_rate = read32(*this->f);
    this->header.byte_rate = read32(*this->f);
    this->header.block_align = read16(*this->f);
    this->header.bits_per_sample = read16(*this->f);

    if (this->header.audio_format != 1 || this->header.num_channels != 1 || this->header.sample_rate != 44100 ||
        this->header.byte_rate != 88200 || this->header.block_align != 2 || this->header.bits_per_sample != 16) {
        throw runtime_error("Format not supported");
    }


    this->f->read(s.data(), 4);
    while (s != "data" && !f->eof()) {
        chunkSize = read32(*this->f);
        this->f->seekg(chunkSize+(chunkSize%2), std::ios::cur);
        this->f->read(s.data(), 4);
    }

    if (f->eof()) {
        throw runtime_error("Data chunk not found");
    }

    this->header.dat_size = read32(*this->f);
    this->data_offset = this->f->tellg();
}

int16_t WavReader::read() {
    const uint16_t sample = read16(*this->f);
    if (sample <= INT16_MAX) {
        return static_cast<int16_t>(sample);
    }
    return static_cast<int16_t>(static_cast<int32_t>(sample) - 0x10000);
}

void WavReader::seek(uint32_t pos) {
    int t = this->data_offset+pos*this->header.byte_rate;
    this->f->clear();
    this->f->seekg(t);
}

void WavReader::seek_exact(uint32_t pos) {
    this->f->clear();
    this->f->seekg(pos);
}

uint32_t WavReader::tell() const {
    uint32_t t = this->f->tellg();
    if (t<0 || this->header.file_size<t) return -1;
    t-=this->data_offset;
    t/=this->header.byte_rate;
    return t;
}

uint32_t WavReader::tell_exact() const {
    uint32_t t = this->f->tellg();
    if (t<0 || this->header.file_size<t) return -1;
    return t;
}

void WavReader::close() {
    this->f->close();
    delete this->f;
}

WavHeader WavReader::get_header() {
    return this->header;
}

uint32_t WavReader::get_byte_rate() const {
    return this->header.byte_rate;
}
