/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Or.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Or.hpp"
#include <vector>

nts::Or::Or()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(OR_N_PINS);
}

nts::Tristate nts::Or::compute(std::size_t pin)
{
    if (pin > OR_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != OR_OUTPUT)
        return nts::Tristate::Undefined;

    this->_isProcessing = true;
    nts::Tristate value1 = nts::getInputValue(this->pinLinks[OR_INPUT1 - 1], this);
    nts::Tristate value2 = nts::getInputValue(this->pinLinks[OR_INPUT2 - 1], this);
    this->_isProcessing = false;

    return Or::OrOperation(value1, value2);
}

void nts::Or::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { OR_INPUT1, OR_INPUT2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}

nts::Tristate nts::Or::OrOperation(nts::Tristate value1, nts::Tristate value2)
{
    if ((value1 == nts::Tristate::True && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::False) || 
        (value1 == nts::Tristate::False && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::Undefined && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::Undefined)
    )
        return nts::Tristate::True;
    if (value1 == nts::Tristate::False && value2 == nts::Tristate::False)
        return nts::Tristate::False;
    return nts::Tristate::Undefined;
}
