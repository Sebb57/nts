/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 2716.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "2716.hpp"
#include <fstream>
#include <vector>

nts::Rom::Rom()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_2716_N_PINS);

    std::ifstream file;

    file.open("rom.bin", std::ios_base::binary);
    if (!file)
        throw RomFileNotFoundException();
    file.read(this->memory, sizeof(this->memory));
    file.close();
}

nts::Tristate nts::Rom::compute(std::size_t pin)
{
    if (pin > _2716_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != _2716_OUTPUTO0 &&
        pin != _2716_OUTPUTO1 &&
        pin != _2716_OUTPUTO2 &&
        pin != _2716_OUTPUTO3 &&
        pin != _2716_OUTPUTO4 &&
        pin != _2716_OUTPUTO5 &&
        pin != _2716_OUTPUTO6 &&
        pin != _2716_OUTPUTO7
    )
        return nts::Tristate::Undefined;

    this->_isProcessing = true;

    nts::Tristate ceb = nts::getInputValue(this->pinLinks[_2716_INPUTCEB - 1], this);
    nts::Tristate oeb = nts::getInputValue(this->pinLinks[_2716_INPUTOEB - 1], this);
    if (ceb || oeb) {
        this->_isProcessing = false;
        return nts::Tristate::Undefined;
    }

    std::size_t inputsPin[] = { _2716_INPUTA0, _2716_INPUTA1, _2716_INPUTA2, _2716_INPUTA3, _2716_INPUTA4, _2716_INPUTA5,
                                _2716_INPUTA6, _2716_INPUTA7, _2716_INPUTA8, _2716_INPUTA9, _2716_INPUTA10 };

    nts::Tristate a = nts::Tristate::Undefined;
    unsigned short int address = 0;

    for (int i = 0; i < 11; i++) {
        a = nts::getInputValue(this->pinLinks[inputsPin[i] - 1], this);
        if (a == nts::Tristate::Undefined) {
            this->_isProcessing = false;
            return nts::Tristate::Undefined;
        }
        if (a == nts::Tristate::True)
            address += 1 << i;
    }

    char res = this->memory[address];

    std::size_t outputsPin[] = { _2716_OUTPUTO0, _2716_OUTPUTO1, _2716_OUTPUTO2, _2716_OUTPUTO3,
                                _2716_OUTPUTO4, _2716_OUTPUTO5, _2716_OUTPUTO6, _2716_OUTPUTO7 };

    this->_isProcessing = false;
    for (int i = 0; i < 8; i++) {
        if (pin == outputsPin[i]) {
            res = (res >> i) & 1;
            if (res)
                return nts::Tristate::True;
            return nts::Tristate::False;
        }
    }
    return nts::Tristate::Undefined;
}

void nts::Rom::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        return;
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _2716_INPUTA0, _2716_INPUTA1, _2716_INPUTA2, _2716_INPUTA3, _2716_INPUTA4, _2716_INPUTA5,
                                _2716_INPUTA6, _2716_INPUTA7, _2716_INPUTA8, _2716_INPUTA9, _2716_INPUTA10,
                                _2716_INPUTCEB, _2716_INPUTOEB };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
