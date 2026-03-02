/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4512.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4512.hpp"
#include <vector>

nts::Selector::Selector()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4512_N_PINS);
}

nts::Tristate nts::Selector::compute(std::size_t pin)
{
    if (pin > _4512_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != _4512_OUTPUTZ)
        return nts::Tristate::Undefined;
    this->_isProcessing = true;

    nts::Tristate oeb = nts::getInputValue(this->pinLinks[_4512_INPUTOEB - 1], this);
    if (oeb) {
        this->_isProcessing = false;
        return nts::Tristate::Undefined;
    }
    nts::Tristate inhibit = nts::getInputValue(this->pinLinks[_4512_INPUT_INHIBIT - 1], this);
    if (inhibit) {
        this->_isProcessing = false;
        return nts::Tristate::False;
    }

    nts::Tristate a = nts::getInputValue(this->pinLinks[_4512_INPUTA - 1], this);
    nts::Tristate b = nts::getInputValue(this->pinLinks[_4512_INPUTB - 1], this);
    nts::Tristate c = nts::getInputValue(this->pinLinks[_4512_INPUTC - 1], this);

    if (a == nts::Tristate::Undefined || b == nts::Tristate::Undefined || c == nts::Tristate::Undefined) {
        this->_isProcessing = false;
        return nts::Tristate::Undefined;
    }

    unsigned int n = 0;
    if (a == nts::Tristate::True)
        n += 1;
    if (b == nts::Tristate::True)
        n += 1 << 1;
    if (c == nts::Tristate::True)
        n += 1 << 2;

    int dataPins[] = { _4512_INPUTX0, _4512_INPUTX1, _4512_INPUTX2, _4512_INPUTX3, _4512_INPUTX4, _4512_INPUTX5, _4512_INPUTX6, _4512_INPUTX7 };

    nts::Tristate res = nts::getInputValue(this->pinLinks[dataPins[n] - 1], this);
    this->_isProcessing = false;
    return res;
}

void nts::Selector::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        return;
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4512_INPUT_INHIBIT, _4512_INPUTOEB, _4512_INPUTA, _4512_INPUTB, _4512_INPUTC, 
                                _4512_INPUTX0, _4512_INPUTX1, _4512_INPUTX2, _4512_INPUTX3,
                                _4512_INPUTX4, _4512_INPUTX5, _4512_INPUTX6, _4512_INPUTX7 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
