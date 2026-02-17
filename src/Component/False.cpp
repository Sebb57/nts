/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** False.cpp
*/

#include "False.hpp" 

nts::FalseComponent::FalseComponent()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(FALSE_N_PINS);
}

nts::Tristate nts::FalseComponent::compute(std::size_t pin)
{
    if (pin > FALSE_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    return nts::False;
}
