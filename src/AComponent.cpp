/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** AComponent
*/

#include "AComponent.hpp"

void nts::AComponent::simulate(std::size_t tick)
{
    // if (tick == this->computedTick)
        // return;
    // this->compute();
    this->computedTick = tick;
}
