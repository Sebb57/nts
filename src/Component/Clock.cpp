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
    if (pin > CLOCK_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    return this->_state;
}

void nts::Clock::setState(nts::Tristate newState)
{
    this->_nextState = newState;
    this->hasChanged = true;
}

void nts::Clock::simulate(std::size_t tick)
{
    if (this->lastComputedTick == tick)
        return;

    this->lastComputedTick = tick;

    if (this->hasChanged) {
        this->hasChanged = false;
        this->_state = this->_nextState;
        return;
    }

    switch (this->_state) {
        case nts::True:
            this->_state = nts::False;
            break;
        case nts::False:
            this->_state = nts::True;
            break;
        default:
            this->_state = nts::Undefined;
            break;
    }
    this->_nextState = this->_state;
}

std::ostream& nts::operator<<(std::ostream& s, Clock& i)
{
    switch (i.compute(CLOCK_N_PINS)) {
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
