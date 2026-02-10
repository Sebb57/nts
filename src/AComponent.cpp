/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** AComponent
*/

#include "AComponent.hpp"

void nts::AComponent::simulate(std::size_t tick)
{
    if (tick == this->computedTick)
        return;
    for (std::size_t i = 0; i < this->pinLinks.size(); i++)
        this->compute(i + 1);
    this->computedTick = tick;
}

void nts::AComponent::setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin, nts::Link::LinkType linkType)
{
    if (pin >= this->pinLinks.size())
        throw nts::OutOfRangeException();

    Link link { linkType, other, otherPin };

    this->pinLinks[pin].push_back(link);
}

std::vector<nts::Link>& nts::AComponent::getLink(std::size_t pin)
{
    if (pin >= this->pinLinks.size())
        throw nts::OutOfRangeException();
    return this->pinLinks[pin];
}

std::vector<nts::Link> nts::AComponent::getLink(std::size_t pin) const
{
    if (pin >= this->pinLinks.size())
        throw nts::OutOfRangeException();
    return this->pinLinks[pin];
}
