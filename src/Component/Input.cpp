/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Input.cpp
*/

#include "Input.hpp"

nts::Input::Input()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(INPUT_N_PINS);
}

nts::Tristate nts::Input::compute(std::size_t pin)
{
    if (pin > INPUT_N_PINS || pin == 0)
        throw nts::OutOfRangeException();

    return this->_state;
}

std::ostream& nts::operator<<(std::ostream& s, Input& i)
{
    switch (i.compute(INPUT_N_PINS)) {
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
