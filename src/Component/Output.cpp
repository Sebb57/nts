/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Output.cpp
*/

#include "Output.hpp"
#include "NanoTekSpice.hpp"

nts::Output::Output()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(OUTPUT_N_PINS);
}

nts::Tristate nts::Output::compute(std::size_t pin)
{
    if (pin > OUTPUT_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    return nts::getInputValue(this->pinLinks[OUTPUT_INPUT - 1], this);
}

void nts::Output::simulate(std::size_t tick)
{
    if (this->lastComputedTick == tick)
        return;

    for (auto link: this->pinLinks[OUTPUT_INPUT - 1])
        link.component.simulate(tick);

    this->lastComputedTick = tick;
}

std::ostream& nts::operator<<(std::ostream& s, Output& i)
{
    switch (i.compute(OUTPUT_INPUT)) {
        case nts::True:
            s << "1";
            break;
        case nts::False:
            s << "0";
            break;
        default:
            s << "U";
    }
    return s;
}
