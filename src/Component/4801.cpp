/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4801.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4801.hpp"
#include <vector>

nts::Ram::Ram()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4801_N_PINS);
}

nts::Tristate nts::Ram::compute(std::size_t pin)
{
    if (pin > _4801_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != _4801_DQ0 &&
        pin != _4801_DQ1 &&
        pin != _4801_DQ2 &&
        pin != _4801_DQ3 &&
        pin != _4801_DQ4 &&
        pin != _4801_DQ5 &&
        pin != _4801_DQ6 &&
        pin != _4801_DQ7
    )
        return nts::Tristate::Undefined;
    this->_isProcessing = true;

    nts::Tristate ceb = nts::getInputValue(this->pinLinks[_4801_INPUTCEB - 1], this);
    if (ceb) {
        this->_isProcessing = false;
        return nts::Tristate::Undefined;
    }

    nts::Tristate mode = nts::getInputValue(this->pinLinks[_4801_INPUTWEB - 1], this);
    nts::Tristate oeb = nts::getInputValue(this->pinLinks[_4801_INPUTOEB - 1], this);
    if (mode == nts::Tristate::Undefined || oeb == nts::Tristate::Undefined || (mode == nts::Tristate::True && oeb == nts::Tristate::True)) {
        this->_isProcessing = false;
        return nts::Tristate::Undefined;
    }

    std::size_t inputsPin[] = { _4801_INPUTA0, _4801_INPUTA1, _4801_INPUTA2, _4801_INPUTA3, _4801_INPUTA4,
                                _4801_INPUTA5, _4801_INPUTA6, _4801_INPUTA7, _4801_INPUTA8, _4801_INPUTA9 };

    nts::Tristate a = nts::Tristate::Undefined;
    unsigned short int address = 0;

    for (int i = 0; i < 10; i++) {
        a = nts::getInputValue(this->pinLinks[inputsPin[i] - 1], this);
        if (a == nts::Tristate::Undefined) {
            this->_isProcessing = false;
            return nts::Tristate::Undefined;
        }
        if (a == nts::Tristate::True)
            address += 1 << i;
    }

    std::size_t dataPins[] = { _4801_DQ0, _4801_DQ1, _4801_DQ2, _4801_DQ3,
                                _4801_DQ4, _4801_DQ5, _4801_DQ6, _4801_DQ7 };

    if (mode == nts::Tristate::True) {
        char res = this->memory[address];
        this->_isProcessing = false;
        
        for (int i = 0; i < 8; i++) {
            if (pin == dataPins[i]) {
                res = (res >> i) & 1;
                if (res)
                    return nts::Tristate::True;
                return nts::Tristate::False;
            }
        }
        return nts::Tristate::Undefined;
    }

    nts::Tristate cBit = nts::Tristate::Undefined;
    char c = 0;

    for (int i = 0; i < 8; i++) {
        cBit = nts::getInputValue(this->pinLinks[dataPins[i] - 1], this);
        if (cBit == nts::Tristate::Undefined) {
            this->_isProcessing = false;
            return nts::Tristate::Undefined;
        }
        if (cBit == nts::Tristate::True)
            c += 1 << i;
    }

    this->memory[address] = c;

    this->_isProcessing = false;
    return nts::Tristate::Undefined;
}

void nts::Ram::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        return;
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4801_INPUTA0, _4801_INPUTA1, _4801_INPUTA2, _4801_INPUTA3, _4801_INPUTA4,
                                _4801_INPUTA5, _4801_INPUTA6, _4801_INPUTA7, _4801_INPUTA8, _4801_INPUTA9,
                                _4801_DQ0, _4801_DQ1, _4801_DQ2, _4801_DQ3, _4801_DQ4, _4801_DQ5, _4801_DQ6, _4801_DQ7,
                                _4801_INPUTCEB, _4801_INPUTNC, _4801_INPUTOEB, _4801_INPUTWEB };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
