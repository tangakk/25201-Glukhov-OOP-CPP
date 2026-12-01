//
// Created by tangakk on 30.11.2026.
//

#include "Converter.h"

#include <algorithm>

using std::make_unique;
using std::clamp;

void ConverterParams::move(ConverterParams &sacrifice) {
    this->start = sacrifice.start;
    this->end = sacrifice.end;
    this->extra1 = sacrifice.extra1;
    this->extra2 = sacrifice.extra2;
    this->input1 = std::move(sacrifice.input1);
    this->input2 = std::move(sacrifice.input2);
    this->output = std::move(sacrifice.output);
}

MuteConverter::MuteConverter(ConverterParams &p) {
    this->params.move(p);
}

void MuteConverter::convert() {
    this->params.input1->seek(this->params.start);
    this->params.output->seek(this->params.start);
    while (this->params.input1->tell() < this->params.end && this->params.input1->tell() != -1) {
        this->params.output->write(0);
        this->params.input1->read();
    }
}

MixConverter::MixConverter(ConverterParams &p) {
    this->params.move(p);
}

void MixConverter::convert() {
    this->params.input1->seek(this->params.start);
    this->params.input2->seek(this->params.start);
    this->params.output->seek(this->params.start);

    while (this->params.input1->tell() != -1 && this->params.input1->tell() < this->params.end) {
        if (this->params.input2->tell() != -1) {
            const int32_t sample1 = this->params.input1->read();
            const int32_t sample2 = this->params.input2->read();
            this->params.output->write(static_cast<int16_t>((sample1 + sample2) / 2));
        } else {
            this->params.output->write(this->params.input1->read());
        }
    }
}

EchoConverter::EchoConverter(ConverterParams &p) {
    this->params.move(p);
}

void EchoConverter::convert() {
    this->params.input1->seek(this->params.start);
    this->params.output->seek(this->params.start);

    uint32_t t = this->params.extra1 * this->params.input1->get_byte_rate();

    while (this->params.input1->tell() != this->params.end && this->params.input1->tell() != -1) {
        if (this->params.input1->tell_exact() < t) {
            this->params.output->write(this->params.input1->read());
        } else {
            const int32_t sample1 = this->params.input1->read();
            uint32_t a = this->params.input1->tell_exact();
            this->params.input1->seek_exact(a-t);
            const int32_t sample2 = this->params.input1->read();
            const int16_t val = static_cast<int16_t>(clamp(sample1 + sample2*this->params.extra2, -32768.0f, 32767.0f));
            this->params.output->write(val);
            this->params.input1->seek_exact(a);
        }
    }
}

ReplaceConverter::ReplaceConverter(ConverterParams &p) {
    this->params.move(p);
}

void ReplaceConverter::convert() {
    this->params.input1->seek(this->params.start);
    this->params.input2->seek(this->params.start);
    this->params.output->seek(this->params.start);

    while (this->params.input1->tell() != -1 && this->params.input1->tell() < this->params.end) {
        if (this->params.input2->tell() != -1) {
            this->params.output->write(this->params.input2->read());
            this->params.input1->read();
        } else {
            this->params.output->write(this->params.input1->read());
        }
    }
}

MultiplyConverter::MultiplyConverter(ConverterParams &p) {
    this->params.move(p);
}

void MultiplyConverter::convert() {
    this->params.input1->seek(this->params.start);
    this->params.output->seek(this->params.start);

    while (this->params.input1->tell() != -1 && this->params.input1->tell() < this->params.end) {
        const int32_t sample = this->params.input1->read();
        const int16_t val = static_cast<int16_t>(clamp(sample * this->params.extra1, -32768.0f, 32767.0f));
        this->params.output->write(val);
    }
}

unique_ptr<Converter> MuteConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<MuteConverter>(p);
}

unique_ptr<Converter> MixConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<MixConverter>(p);
}

unique_ptr<Converter> EchoConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<EchoConverter>(p);
}

unique_ptr<Converter> ReplaceConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<ReplaceConverter>(p);
}

unique_ptr<Converter> MultiplyConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<MultiplyConverter>(p);
}