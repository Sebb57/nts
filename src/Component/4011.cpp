/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4011.cpp
*/

#include "IComponent.hpp"
#include "Nand.hpp"
#include "NanoTekSpice.hpp"
#include "4011.hpp"
#include <vector>

nts::FourNand::FourNand()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4011_N_PINS);
}

nts::Tristate nts::FourNand::compute(std::size_t pin)
{
    if (pin > _4011_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != _4011_OUTPUT1 &&
        pin != _4011_OUTPUT2 &&
        pin != _4011_OUTPUT3 &&
        pin != _4011_OUTPUT4
    )
        return nts::Tristate::Undefined;
    this->_isProcessing = true;

    nts::Tristate value1 = nts::Tristate::Undefined;
    nts::Tristate value2 = nts::Tristate::Undefined;

    switch (pin) {
        case _4011_OUTPUT1:
            value1 = nts::getInputValue(this->pinLinks[_4011_INPUT1_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4011_INPUT1_2 - 1], this);
            break;
        case _4011_OUTPUT2:
            value1 = nts::getInputValue(this->pinLinks[_4011_INPUT2_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4011_INPUT2_2 - 1], this);
            break;
        case _4011_OUTPUT3:
            value1 = nts::getInputValue(this->pinLinks[_4011_INPUT3_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4011_INPUT3_2 - 1], this);
            break;
        case _4011_OUTPUT4:
            value1 = nts::getInputValue(this->pinLinks[_4011_INPUT4_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4011_INPUT4_2 - 1], this);
            break;
        default:
            this->_isProcessing = false;
            return nts::Tristate::Undefined;
    }

    return Nand::NandOperation(value1, value2);
}

void nts::FourNand::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4011_INPUT1_1, _4011_INPUT1_2, _4011_INPUT2_1, _4011_INPUT2_2,
                                _4011_INPUT3_1, _4011_INPUT3_2, _4011_INPUT4_1, _4011_INPUT4_2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
