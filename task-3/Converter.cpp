//
// Created by tangakk on 30.11.2026.
//

#include "Converter.h"

#include <algorithm>
#include <stdexcept>

using std::make_unique;
using std::clamp;

void ConverterParams::move(ConverterParams &sacrifice) {
    this->start = sacrifice.start;
    this->end = sacrifice.end;
    this->input1 = std::move(sacrifice.input1);
    this->input2 = std::move(sacrifice.input2);
    this->output = std::move(sacrifice.output);
}

MuteConverter::MuteConverter(ConverterParams &p) {
    this->params = make_unique<ConverterParams>();
    this->params->move(p);
}

void MuteConverter::convert() {
    this->params->input1->seek(this->params->start);
    this->params->output->seek(this->params->start);
    while (this->params->input1->tell() < this->params->end && this->params->input1->tell() != -1) {
        this->params->output->write(0);
        this->params->input1->read();
    }
}

MixConverter::MixConverter(ConverterParams &p) {
    this->params = make_unique<ConverterParams>();
    this->params->move(p);
}

void MixConverter::convert() {
    this->params->input1->seek(this->params->start);
    this->params->input2->seek(this->params->start);
    this->params->output->seek(this->params->start);

    while (this->params->input1->tell() != -1 && this->params->input1->tell() < this->params->end) {
        if (this->params->input2->tell() != -1) {
            const int32_t sample1 = this->params->input1->read();
            const int32_t sample2 = this->params->input2->read();
            this->params->output->write(static_cast<int16_t>((sample1 + sample2) / 2));
        } else {
            this->params->output->write(this->params->input1->read());
        }
    }
}

void EchoConverterParams::move(EchoConverterParams &sacrifice) {
    ConverterParams::move(sacrifice);
    this->delay = sacrifice.delay;
    this->decay = sacrifice.decay;
}

EchoConverter::EchoConverter(EchoConverterParams &p) {
    auto *target = new EchoConverterParams();
    target->move(p);
    this->params.reset(target);
}

void EchoConverter::convert() {
    auto *echoParams = dynamic_cast<EchoConverterParams*>(this->params.get());
    if (!echoParams) {
        return;
    }

    this->params->input1->seek(this->params->start);
    this->params->output->seek(this->params->start);

    uint32_t t = echoParams->delay * this->params->input1->get_byte_rate();

    while (this->params->input1->tell() != this->params->end && this->params->input1->tell() != -1) {
        if (this->params->input1->tell_exact() < t) {
            this->params->output->write(this->params->input1->read());
        } else {
            const int32_t sample1 = this->params->input1->read();
            uint32_t a = this->params->input1->tell_exact();
            this->params->input1->seek_exact(a-t);
            const int32_t sample2 = this->params->input1->read();
            const int16_t val = static_cast<int16_t>(clamp(sample1 + sample2*echoParams->decay, -32768.0f, 32767.0f));
            this->params->output->write(val);
            this->params->input1->seek_exact(a);
        }
    }
}

ReplaceConverter::ReplaceConverter(ConverterParams &p) {
    this->params = make_unique<ConverterParams>();
    this->params->move(p);
}

void ReplaceConverter::convert() {
    this->params->input1->seek(this->params->start);
    this->params->input2->seek(this->params->start);
    this->params->output->seek(this->params->start);

    while (this->params->input1->tell() != -1 && this->params->input1->tell() < this->params->end) {
        if (this->params->input2->tell() != -1) {
            this->params->output->write(this->params->input2->read());
            this->params->input1->read();
        } else {
            this->params->output->write(this->params->input1->read());
        }
    }
}

void MultiplyConverterParams::move(MultiplyConverterParams &sacrifice) {
    ConverterParams::move(sacrifice);
    this->factor = sacrifice.factor;
}

MultiplyConverter::MultiplyConverter(MultiplyConverterParams &p) {
    auto *target = new MultiplyConverterParams();
    target->move(p);
    this->params.reset(target);
}

void MultiplyConverter::convert() {
    auto *multiplyParams = dynamic_cast<MultiplyConverterParams*>(this->params.get());
    if (!multiplyParams) {
        return;
    }

    this->params->input1->seek(this->params->start);
    this->params->output->seek(this->params->start);

    while (this->params->input1->tell() != -1 && this->params->input1->tell() < this->params->end) {
        const int32_t sample = this->params->input1->read();
        const int16_t val = static_cast<int16_t>(clamp(sample * multiplyParams->factor, -32768.0f, 32767.0f));
        this->params->output->write(val);
    }
}

unique_ptr<Converter> MuteConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<MuteConverter>(p);
}

unique_ptr<Converter> MixConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<MixConverter>(p);
}

unique_ptr<Converter> EchoConverterFactory::createConverter(ConverterParams &p) {
    auto *echoParams = dynamic_cast<EchoConverterParams*>(&p);
    if (!echoParams) {
        throw std::runtime_error("Invalid echo parameters");
    }
    return make_unique<EchoConverter>(*echoParams);
}

unique_ptr<Converter> ReplaceConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<ReplaceConverter>(p);
}

unique_ptr<Converter> MultiplyConverterFactory::createConverter(ConverterParams &p) {
    auto *multiplyParams = dynamic_cast<MultiplyConverterParams*>(&p);
    if (!multiplyParams) {
        throw std::runtime_error("Invalid multiply parameters");
    }
    return make_unique<MultiplyConverter>(*multiplyParams);
}
