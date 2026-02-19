/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4081.cpp
*/

#include "And.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4081.hpp"
#include <vector>

nts::FourAnd::FourAnd()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4081_N_PINS);
    // this->_ands = std::vector<std::unique_ptr<And>>(_4081_N_AND);

    // std::vector<std::vector<std::size_t>> inputPins { {_4081_INPUT1_1, _4081_INPUT1_2}, {_4081_INPUT2_1, _4081_INPUT2_2}, {_4081_INPUT3_1, _4081_INPUT3_2}, {_4081_INPUT4_1, _4081_INPUT4_2} };
    // std::vector<std::size_t> outputPins { _4081_OUTPUT1, _4081_OUTPUT2, _4081_OUTPUT3, _4081_OUTPUT4 };
    // std::vector<std::size_t> andInputPins { AND_INPUT1, AND_INPUT2 };

    // for (std::size_t i = 0; i < _4081_N_AND; i++) {
    //     for (std::size_t j = 0; j < 2; j++) {
    //         this->setLink(inputPins[i][j], *this->_ands[i].get(), andInputPins[j]);
    //         this->_ands[i]->setLink(andInputPins[j], *this, inputPins[i][j]);
    //     }
    //     this->setLink(outputPins[i], *this->_ands[i].get(), AND_OUTPUT);
    //     this->_ands[i]->setLink(AND_OUTPUT, *this, outputPins[i]);
    // }
}

nts::Tristate nts::FourAnd::compute(std::size_t pin)
{
    if (pin > _4081_N_PINS || pin == 0)
    throw nts::OutOfRangeException();
    if (pin != _4081_OUTPUT1 &&
        pin != _4081_OUTPUT2 &&
        pin != _4081_OUTPUT3 &&
        pin != _4081_OUTPUT4
    )
        return nts::Tristate::Undefined;

    nts::Tristate value1 = nts::Tristate::Undefined;
    nts::Tristate value2 = nts::Tristate::Undefined;

    switch (pin) {
        case _4081_OUTPUT1:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT1_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT1_2 - 1], this);
            break;
        case _4081_OUTPUT2:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT2_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT2_2 - 1], this);
            break;
        case _4081_OUTPUT3:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT3_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT3_2 - 1], this);
            break;
        case _4081_OUTPUT4:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT4_1 - 1], this);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT4_2 - 1], this);
            break;
        default:
            return nts::Tristate::Undefined;
    }

    return And::AndOperation(value1, value2);
}

void nts::FourAnd::simulate(std::size_t tick)
{
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4081_INPUT1_1, _4081_INPUT1_2, _4081_INPUT2_1, _4081_INPUT2_2,
                                _4081_INPUT3_1, _4081_INPUT3_2, _4081_INPUT4_1, _4081_INPUT4_2 };

    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);

    this->lastComputedTick = tick;
}
