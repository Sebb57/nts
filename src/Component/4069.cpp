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
    if (pin > _4069_N_PINS || pin == _4069_VSS)
    throw nts::OutOfRangeException();
    if (pin != _4069_OUTPUT1 &&
        pin != _4069_OUTPUT2 &&
        pin != _4069_OUTPUT3 &&
        pin != _4069_OUTPUT4
    )
        return nts::Tristate::Undefined;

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
            return nts::Tristate::Undefined;
    }

    return Not::NotOperation(value);
}
