/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** IComponent.cpp
*/

#include "IComponent.hpp"

std::ostream& nts::operator<<(std::ostream& s, const nts::Tristate& tristate)
{
    switch (tristate) {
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

