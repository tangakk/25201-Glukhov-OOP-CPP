//
// Created by tangakk on 30.11.2026.
//

#include "Converter.h"

using std::make_unique;

MuteConverter::MuteConverter(const ConverterParams &p) {
    this->params = p;
}

void MuteConverter::convert() {
    this->params.input1->seek(0);
    while (this->params.input1->tell() != this->params.start && this->params.input1->tell() != -1) {
        this->params.output->write(this->params.input1->read());
    }

    this->params.input1->seek(this->params.start);
    while (this->params.input1->tell() != this->params.end && this->params.input1->tell() != -1) {
        this->params.output->write(0);
    }

    this->params.input1->seek(this->params.end);
    while (this->params.input1->tell() != -1) {
        this->params.output->write(this->params.input1->read());
    }
}

MixConverter::MixConverter(const ConverterParams &p) {
    this->params = p;
}

void MixConverter::convert() {
    this->params.input1->seek(0);
    while (this->params.input1->tell() != this->params.start && this->params.input1->tell() != -1) {
        this->params.output->write(this->params.input1->read());
    }

    this->params.input1->seek(this->params.start);
    this->params.input2->seek(this->params.start);

    while (this->params.input1->tell() != -1) {
        if (this->params.input2->tell() != -1) {
            this->params.output->write((this->params.input2->read()+this->params.input1->read())/2);
        } else {
            this->params.output->write(this->params.input1->read());
        }
    }
}

unique_ptr<Converter> MuteConverterFactory::createConverter(const ConverterParams &p) {
    return make_unique<MixConverter>(p);
}

unique_ptr<Converter> MixConverterFactory::createConverter(const ConverterParams &p) {
    return make_unique<MixConverter>(p);
}
