/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Xor.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Xor.hpp"
#include <vector>

nts::Xor::Xor()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(XOR_N_PINS);
}

nts::Tristate nts::Xor::compute(std::size_t pin)
{
    if (pin > XOR_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != XOR_OUTPUT)
        return nts::Tristate::Undefined;

    this->_isProcessing = true;
    nts::Tristate value1 = nts::getInputValue(this->pinLinks[XOR_INPUT1 - 1], this);
    nts::Tristate value2 = nts::getInputValue(this->pinLinks[XOR_INPUT2 - 1], this);
    this->_isProcessing = false;

    return Xor::XorOperation(value1, value2);
}

void nts::Xor::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { XOR_INPUT1, XOR_INPUT2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}

nts::Tristate nts::Xor::XorOperation(nts::Tristate value1, nts::Tristate value2)
{
    if ((value1 == nts::Tristate::True && value2 == nts::Tristate::False) || 
        (value1 == nts::Tristate::False && value2 == nts::Tristate::True)
    )
        return nts::Tristate::True;
    if ((value1 == nts::Tristate::False && value2 == nts::Tristate::False) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::True)
    )
        return nts::Tristate::False;
    return nts::Tristate::Undefined;
}
