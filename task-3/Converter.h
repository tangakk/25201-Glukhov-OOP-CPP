//
// Created by tangakk on 30.11.2026.
//

#ifndef CPP_CONVERTER_H
#define CPP_CONVERTER_H
#include <cstdint>
#include <memory>

#include "ReaderWriter.h"

using std::unique_ptr;

struct ConverterParams {
    uint32_t start, end;
    Reader *input1, *input2;
    Writer *output;
};

class Converter {
protected:
    ConverterParams params;

public:
    virtual ~Converter() = default;

    virtual void convert() = 0;
};

class MuteConverter : public Converter {
public:
    MuteConverter(const ConverterParams &p);

    ~MuteConverter();

    void convert() override;
};

class MixConverter : public Converter {
public:
    MixConverter(const ConverterParams &p);

    ~MixConverter();

    void convert() override;
};

class ConverterFactory {
public:
    virtual ~ConverterFactory() = default;
    virtual unique_ptr<Converter> createConverter(const ConverterParams &p) = 0;
};

class MuteConverterFactory : public ConverterFactory {
    unique_ptr<Converter> createConverter(const ConverterParams &p) override;
};

class MixConverterFactory : public ConverterFactory {
    unique_ptr<Converter> createConverter(const ConverterParams &p) override;
};

#endif //CPP_CONVERTER_H
