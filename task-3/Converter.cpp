//
// Created by tangakk on 30.11.2026.
//

#include "Converter.h"

using std::make_unique;

void ConverterParams::move(ConverterParams &sacrifice) {
    this->start = sacrifice.start;
    this->end = sacrifice.end;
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
    while (this->params.input1->tell() != this->params.end && this->params.input1->tell() != -1) {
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

    while (this->params.input1->tell() != -1) {
        if (this->params.input2->tell() != -1) {
            const int32_t sample1 = this->params.input1->read();
            const int32_t sample2 = this->params.input2->read();
            this->params.output->write(static_cast<int16_t>((sample1 + sample2) / 2));
        } else {
            this->params.output->write(this->params.input1->read());
        }
    }
}

unique_ptr<Converter> MuteConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<MuteConverter>(p);
}

unique_ptr<Converter> MixConverterFactory::createConverter(ConverterParams &p) {
    return make_unique<MixConverter>(p);
}
