/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Nor.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Nor.hpp"
#include <vector>

nts::Nor::Nor()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(NOR_N_PINS);
}

nts::Tristate nts::Nor::compute(std::size_t pin)
{
    if (pin > NOR_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != NOR_OUTPUT)
        return nts::Tristate::Undefined;

    this->_isProcessing = true;
    nts::Tristate value1 = nts::getInputValue(this->pinLinks[NOR_INPUT1 - 1], this);
    nts::Tristate value2 = nts::getInputValue(this->pinLinks[NOR_INPUT2 - 1], this);
    this->_isProcessing = false;

    return Nor::NorOperation(value1, value2);
}

void nts::Nor::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { NOR_INPUT1, NOR_INPUT2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}

nts::Tristate nts::Nor::NorOperation(nts::Tristate value1, nts::Tristate value2)
{
    if ((value1 == nts::Tristate::True && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::False) || 
        (value1 == nts::Tristate::False && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::Undefined && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::Undefined)
    )
        return nts::Tristate::False;
    if (value1 == nts::Tristate::False && value2 == nts::Tristate::False)
        return nts::Tristate::True;
    return nts::Tristate::Undefined;
}
