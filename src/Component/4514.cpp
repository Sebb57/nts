/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4514.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4514.hpp"
#include <vector>

nts::Decoder::Decoder()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4514_N_PINS);
}

nts::Tristate nts::Decoder::compute(std::size_t pin)
{
    if (pin > _4514_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();

    if (pin != _4514_OUTPUTS0 &&
        pin != _4514_OUTPUTS1 &&
        pin != _4514_OUTPUTS2 &&
        pin != _4514_OUTPUTS3 &&
        pin != _4514_OUTPUTS4 &&
        pin != _4514_OUTPUTS5 &&
        pin != _4514_OUTPUTS6 &&
        pin != _4514_OUTPUTS7 &&
        pin != _4514_OUTPUTS8 &&
        pin != _4514_OUTPUTS9 &&
        pin != _4514_OUTPUTS10 &&
        pin != _4514_OUTPUTS11 &&
        pin != _4514_OUTPUTS12 &&
        pin != _4514_OUTPUTS13 &&
        pin != _4514_OUTPUTS14 &&
        pin != _4514_OUTPUTS15)
        return nts::Tristate::Undefined;
    this->_isProcessing = true;

    nts::Tristate inhibit = nts::getInputValue(this->pinLinks[_4514_INPUT_INHIBIT - 1], this);
    if (inhibit == nts::Tristate::Undefined) {
        this->_isProcessing = false;
        return nts::Tristate::Undefined;
    }
    if (inhibit == nts::Tristate::True) {
        this->_isProcessing = false;
        return nts::Tristate::False;
    }

    nts::Tristate strobe = nts::getInputValue(this->pinLinks[_4514_INPUT_STROBE - 1], this);
    if (strobe == nts::Tristate::Undefined) {
        this->_isProcessing = false;
        return nts::Tristate::Undefined;
    }
    if (strobe == nts::Tristate::True) {
        this->_isProcessing = false;
        return nts::Tristate::False;
    }

    nts::Tristate a = nts::getInputValue(this->pinLinks[_4514_INPUTA - 1], this);
    nts::Tristate b = nts::getInputValue(this->pinLinks[_4514_INPUTB - 1], this);
    nts::Tristate c = nts::getInputValue(this->pinLinks[_4514_INPUTC - 1], this);
    nts::Tristate d = nts::getInputValue(this->pinLinks[_4514_INPUTD - 1], this);
    this->_isProcessing = false;

    if (a == nts::Tristate::Undefined || b == nts::Tristate::Undefined || c == nts::Tristate::Undefined || d == nts::Tristate::Undefined)
        return nts::Tristate::Undefined;

    std::size_t outputPins[] = { _4514_OUTPUTS0, _4514_OUTPUTS1, _4514_OUTPUTS2, _4514_OUTPUTS3, _4514_OUTPUTS4, _4514_OUTPUTS5, _4514_OUTPUTS6, _4514_OUTPUTS7,
                                _4514_OUTPUTS8, _4514_OUTPUTS9, _4514_OUTPUTS10, _4514_OUTPUTS11, _4514_OUTPUTS12, _4514_OUTPUTS13, _4514_OUTPUTS14, _4514_OUTPUTS15 };

    nts::Tristate inputs[] = { a, b, c, d };
    unsigned int n = 0;
    for (int i = 0; i < 4; i++)
        if (inputs[i] == nts::Tristate::True)
            n += 1 << i;
    for (std::size_t i = 0; i < 16; i++)
        if (pin == outputPins[i]) {
            if (n == i)
                return nts::Tristate::True;
            return nts::Tristate::False;
        }
    return nts::Tristate::Undefined;
}

void nts::Decoder::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4514_INPUTA, _4514_INPUTB, _4514_INPUTC, _4514_INPUTD,
                                _4514_INPUT_INHIBIT, _4514_INPUT_STROBE };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
