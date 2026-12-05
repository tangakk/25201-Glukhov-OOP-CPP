//
// Created by tangakk on 30.11.2026.
//

#ifndef CPP_CONVERTER_H
#define CPP_CONVERTER_H
#include <cstdint>
#include <memory>
#include <vector>

#include "ReaderWriter.h"

using std::unique_ptr;
using std::vector;

class ConverterParams {
public:
    virtual ~ConverterParams() = default;

    uint32_t start, end;
    vector<unique_ptr<Reader>> inputs;
    unique_ptr<Writer> output;

    void move(ConverterParams &sacrifice);
};

class Converter {
public:
    unique_ptr<ConverterParams> params;

    virtual ~Converter() = default;

    virtual void convert() = 0;
};

class MuteConverter : public Converter {
public:
    MuteConverter(ConverterParams &p);

    void convert() override;
};

class MixConverter : public Converter {
public:
    MixConverter(ConverterParams &p);

    void convert() override;
};

class EchoConverterParams : public ConverterParams {
public:
    float delay;
    float decay;

    void move(EchoConverterParams &sacrifice);
};

class EchoConverter : public Converter {
public:
    EchoConverter(EchoConverterParams &p);

    void convert() override;
};

class ReplaceConverter : public Converter {
public:
    ReplaceConverter(ConverterParams &p);

    void convert() override;
};

class MultiplyConverterParams : public ConverterParams {
public:
    float factor;

    void move(MultiplyConverterParams &sacrifice);
};

class MultiplyConverter : public Converter {
public:
    MultiplyConverter(MultiplyConverterParams &p);

    void convert() override;
};

class ConverterFactory {
public:
    virtual ~ConverterFactory() = default;

    virtual unique_ptr<Converter> createConverter(ConverterParams &p) = 0;
};

class MuteConverterFactory : public ConverterFactory {
public:
    unique_ptr<Converter> createConverter(ConverterParams &p) override;
};

class MixConverterFactory : public ConverterFactory {
public:
    unique_ptr<Converter> createConverter(ConverterParams &p) override;
};

class EchoConverterFactory : public ConverterFactory {
public:
    unique_ptr<Converter> createConverter(ConverterParams &p) override;
};

class ReplaceConverterFactory : public ConverterFactory {
public:
    unique_ptr<Converter> createConverter(ConverterParams &p) override;
};

class MultiplyConverterFactory : public ConverterFactory {
public:
    unique_ptr<Converter> createConverter(ConverterParams &p) override;
};

#endif //CPP_CONVERTER_H
