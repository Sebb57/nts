/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Not.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Not.hpp"
#include <vector>

nts::Not::Not()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(NOT_N_PINS);
}

nts::Tristate nts::Not::compute(std::size_t pin)
{
    if (pin > NOT_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (pin != NOT_OUTPUT)
        return nts::Tristate::Undefined;

    nts::Tristate value = nts::getInputValue(this->pinLinks[NOT_INPUT - 1], this);

    return Not::NotOperation(value);
}

void nts::Not::simulate(std::size_t tick)
{
    if (this->lastComputedTick == tick)
        return;

    for (auto link: this->pinLinks[NOT_INPUT - 1])
        link.component.simulate(tick);

    this->lastComputedTick = tick;
}

nts::Tristate nts::Not::NotOperation(nts::Tristate value)
{
    switch (value) {
        case nts::True:
            return nts::False;
        case nts::False:
            return nts::True;
        default:
            return nts::Undefined;
    }
}
