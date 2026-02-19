/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4030.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Xor.hpp"
#include "4030.hpp"
#include <vector>

nts::FourXor::FourXor()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4030_N_PINS);
}

nts::Tristate nts::FourXor::compute(std::size_t pin)
{
    if (pin > _4030_N_PINS || pin == 0)
    throw nts::OutOfRangeException();
    if (pin != _4030_OUTPUT1 &&
        pin != _4030_OUTPUT2 &&
        pin != _4030_OUTPUT3 &&
        pin != _4030_OUTPUT4
    )
        return nts::Tristate::Undefined;

    nts::Tristate value1 = nts::Tristate::Undefined;
    nts::Tristate value2 = nts::Tristate::Undefined;

    switch (pin) {
        case _4030_OUTPUT1:
            value1 = nts::getInputValue(this->pinLinks[_4030_INPUT1_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4030_INPUT1_2 - 1], this);
            break;
        case _4030_OUTPUT2:
            value1 = nts::getInputValue(this->pinLinks[_4030_INPUT2_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4030_INPUT2_2 - 1], this);
            break;
        case _4030_OUTPUT3:
            value1 = nts::getInputValue(this->pinLinks[_4030_INPUT3_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4030_INPUT3_2 - 1], this);
            break;
        case _4030_OUTPUT4:
            value1 = nts::getInputValue(this->pinLinks[_4030_INPUT4_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4030_INPUT4_2 - 1], this);
            break;
        default:
            return nts::Tristate::Undefined;
    }

    return Xor::XorOperation(value1, value2);
}

void nts::FourXor::simulate(std::size_t tick)
{
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4030_INPUT1_1, _4030_INPUT1_2, _4030_INPUT2_1, _4030_INPUT2_2,
                                _4030_INPUT3_1, _4030_INPUT3_2, _4030_INPUT4_1, _4030_INPUT4_2 };

    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);

    this->lastComputedTick = tick;
}
