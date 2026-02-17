/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** AComponent
*/

#include "AComponent.hpp"

void nts::AComponent::setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin)
{
    if (pin > this->pinLinks.size() || pin == 0)
        throw nts::OutOfRangeException();

    Link link { other, otherPin };

    this->pinLinks[pin - 1].push_back(link);
}
