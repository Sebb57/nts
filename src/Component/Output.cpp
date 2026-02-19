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
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin > OUTPUT_N_PINS || pin == 0)
        throw nts::OutOfRangeException();

    this->_isProcessing = true;
    Tristate res = nts::getInputValue(this->pinLinks[OUTPUT_INPUT - 1], this);
    this->_isProcessing = false;
    return res;
}

void nts::Output::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    this->_isProcessing = true;
    for (auto link: this->pinLinks[OUTPUT_INPUT - 1])
        link.component.simulate(tick);
    this->_isProcessing = false;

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
