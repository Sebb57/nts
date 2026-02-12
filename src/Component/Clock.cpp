/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Clock.cpp
*/

#include "Clock.hpp"
#include "IComponent.hpp"

void nts::Clock::simulate(std::size_t tick)
{
    (void) tick;
    switch (this->_state) {
        case nts::True:
            this->_nextState = nts::False;
            break;
        case nts::False:
            this->_nextState = nts::False;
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
