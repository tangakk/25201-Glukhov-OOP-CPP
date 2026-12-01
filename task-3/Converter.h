//
// Created by tangakk on 30.11.2026.
//

#ifndef CPP_CONVERTER_H
#define CPP_CONVERTER_H
#include <cstdint>
#include <memory>

#include "ReaderWriter.h"

using std::unique_ptr;

class ConverterParams {
public:
    uint32_t start, end;
    float extra1, extra2;
    unique_ptr<Reader> input1, input2;
    unique_ptr<Writer> output;

    void move(ConverterParams &sacrifice);
};

class Converter {
public:
    ConverterParams params;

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

class EchoConverter : public Converter {
public:
    EchoConverter(ConverterParams &p);

    void convert() override;
};

class ReplaceConverter : public Converter {
public:
    ReplaceConverter(ConverterParams &p);

    void convert() override;
};

class MultiplyConverter : public Converter {
public:
    MultiplyConverter(ConverterParams &p);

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
