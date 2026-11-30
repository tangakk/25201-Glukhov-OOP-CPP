//
// Created by tangakk on 30.11.2026.
//

#ifndef CPP_READERWRITER_H
#define CPP_READERWRITER_H

#include <cstdint>

class Reader {
    public:
    virtual ~Reader() = default;
    virtual uint32_t read() = 0;
    virtual void seek(uint32_t pos) = 0;
    virtual uint32_t tell() const = 0;
};

class Writer {
    public:
    virtual ~Writer() = default;
    virtual void write(uint32_t data) = 0;
};


#endif //CPP_READERWRITER_H
