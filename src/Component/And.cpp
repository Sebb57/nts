/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** And.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "And.hpp"
#include <vector>

nts::And::And()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(AND_N_PINS);
}

nts::Tristate nts::And::compute(std::size_t pin)
{
    if (pin > AND_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != AND_OUTPUT)
        return nts::Tristate::Undefined;

    this->_isProcessing = true;
    nts::Tristate value1 = nts::getInputValue(this->pinLinks[AND_INPUT1 - 1], this);
    nts::Tristate value2 = nts::getInputValue(this->pinLinks[AND_INPUT2 - 1], this);
    this->_isProcessing = false;

    return And::AndOperation(value1, value2);
}

void nts::And::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { AND_INPUT1, AND_INPUT2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}

nts::Tristate nts::And::AndOperation(nts::Tristate value1, nts::Tristate value2)
{
    if (value1 == nts::Tristate::True && value2 == nts::Tristate::True)
        return nts::Tristate::True;
    if ((value1 == nts::Tristate::False && value2 == nts::Tristate::False) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::False) || 
        (value1 == nts::Tristate::False && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::Undefined && value2 == nts::Tristate::False) ||
        (value1 == nts::Tristate::False && value2 == nts::Tristate::Undefined)
    )
        return nts::Tristate::False;
    return nts::Tristate::Undefined;
}
