/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4069.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Not.hpp"
#include "4069.hpp"
#include <vector>

nts::SixNot::SixNot()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4069_N_PINS);
}

nts::Tristate nts::SixNot::compute(std::size_t pin)
{
    if (pin > _4069_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != _4069_OUTPUT1 &&
        pin != _4069_OUTPUT2 &&
        pin != _4069_OUTPUT3 &&
        pin != _4069_OUTPUT4
    )
        return nts::Tristate::Undefined;
    this->_isProcessing = true;

    nts::Tristate value = nts::Tristate::Undefined;

    switch (pin) {
        case _4069_OUTPUT1:
            value = nts::getInputValue(this->pinLinks[_4069_INPUT1 - 1], this);
            break;
        case _4069_OUTPUT2:
            value = nts::getInputValue(this->pinLinks[_4069_INPUT2 - 1], this);
            break;
        case _4069_OUTPUT3:
            value = nts::getInputValue(this->pinLinks[_4069_INPUT3 - 1], this);
            break;
        case _4069_OUTPUT4:
            value = nts::getInputValue(this->pinLinks[_4069_INPUT4 - 1], this);
            break;
        case _4069_OUTPUT5:
            value = nts::getInputValue(this->pinLinks[_4069_INPUT5 - 1], this);
            break;
        case _4069_OUTPUT6:
            value = nts::getInputValue(this->pinLinks[_4069_INPUT6 - 1], this);
            break;
        default:
            this->_isProcessing = false;
            return nts::Tristate::Undefined;
    }

    this->_isProcessing = false;
    return Not::NotOperation(value);
}

void nts::SixNot::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4069_INPUT1, _4069_INPUT2, _4069_INPUT3, _4069_INPUT4, _4069_INPUT5, _4069_INPUT6 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
