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
    this->nextState = this->state;
    switch (this->nextState) {
        case nts::True:
            this->state = nts::False;
            break;
        case nts::False:
            this->state = nts::False;
            break;
        default:
            this->state = nts::Undefined;
            break;
    }
}
