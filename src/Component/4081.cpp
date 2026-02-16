/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4081.cpp
*/

#include "And.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4081.hpp"
#include <vector>

nts::FourAnd::FourAnd()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4081_N_PINS);
}

nts::Tristate nts::FourAnd::compute(std::size_t pin)
{
    if (pin > _4081_N_PINS || pin == _4081_VSS)
    throw nts::OutOfRangeException();
    if (pin != _4081_OUTPUT1 &&
        pin != _4081_OUTPUT2 &&
        pin != _4081_OUTPUT3 &&
        pin != _4081_OUTPUT4
    )
        return nts::Tristate::Undefined;

    nts::Tristate value1 = nts::Tristate::Undefined;
    nts::Tristate value2 = nts::Tristate::Undefined;

    switch (pin) {
        case _4081_OUTPUT1:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT1_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT1_2 - 1], this);
            break;
        case _4081_OUTPUT2:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT2_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT2_2 - 1], this);
            break;
        case _4081_OUTPUT3:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT3_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT3_2 - 1], this);
            break;
        case _4081_OUTPUT4:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT4_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT4_2 - 1], this);
            break;
        default:
            return nts::Tristate::Undefined;
    }

    return And::AndOperation(value1, value2);
}
