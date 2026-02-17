/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** True.cpp
*/

#include "True.hpp" 

nts::TrueComponent::TrueComponent()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(TRUE_N_PINS);
}

nts::Tristate nts::TrueComponent::compute(std::size_t pin)
{
    if (pin > TRUE_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    return nts::True;
}
