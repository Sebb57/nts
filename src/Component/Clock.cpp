/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Clock.cpp
*/

#include "Clock.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"

nts::Clock::Clock()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(CLOCK_N_PINS);
}

nts::Tristate nts::Clock::compute(std::size_t pin)
{
    if (pin > CLOCK_N_PINS)
        throw nts::OutOfRangeException();
    return nts::getInputValue(this->pinLinks[0]);
}

void nts::Clock::simulate(std::size_t tick)
{
    (void) tick;
    switch (this->_state) {
        case nts::True:
            this->_nextState = nts::False;
            break;
        case nts::False:
            this->_nextState = nts::True;
            break;
        default:
            this->_nextState = nts::Undefined;
            break;
    }
}

void nts::Clock::updateState()
{
    this->_state = this->_nextState;
}
