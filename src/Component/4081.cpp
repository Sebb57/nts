/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4081.cpp
*/

#include "And.hpp"
#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4081.hpp"
#include <vector>

nts::FourAnd::FourAnd()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4081_N_PINS);
    this->_ands = std::vector<std::unique_ptr<IComponent>>(_4081_N_AND);

    std::vector<std::vector<std::size_t>> inputPins { {_4081_INPUT1_1, _4081_INPUT1_2}, {_4081_INPUT2_1, _4081_INPUT2_2}, {_4081_INPUT3_1, _4081_INPUT3_2}, {_4081_INPUT4_1, _4081_INPUT4_2} };
    std::vector<std::size_t> outputPins { _4081_OUTPUT1, _4081_OUTPUT2, _4081_OUTPUT3, _4081_OUTPUT4 };
    std::vector<std::size_t> andInputPins { AND_INPUT1, AND_INPUT2 };

    for (std::size_t i = 0; i < _4081_N_AND; i++) {
        this->_ands[i] = std::move(ComponentFactory::createComponent("and"));
        for (std::size_t j = 0; j < 2; j++)
            this->_ands[i]->setLink(andInputPins[j], *this, inputPins[i][j]);
        this->setLink(outputPins[i], *this->_ands[i].get(), AND_OUTPUT);
    }
}

nts::Tristate nts::FourAnd::compute(std::size_t pin)
{
    if (pin > _4081_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (pin == _4081_INPUT1_1 ||
        pin == _4081_INPUT1_2 ||
        pin == _4081_INPUT2_1 ||
        pin == _4081_INPUT2_2 ||
        pin == _4081_INPUT3_1 ||
        pin == _4081_INPUT3_2 ||
        pin == _4081_INPUT4_1 ||
        pin == _4081_INPUT4_2)
        return getInputValue(this->pinLinks[pin - 1], this);
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != _4081_OUTPUT1 &&
        pin != _4081_OUTPUT2 &&
        pin != _4081_OUTPUT3 &&
        pin != _4081_OUTPUT4
    )
        return nts::Tristate::Undefined;

    nts::Tristate res = nts::Tristate::Undefined;

    this->_isProcessing = true;
    switch (pin) {
        case _4081_OUTPUT1:
            res = this->_ands[0]->compute(AND_OUTPUT);
            break;
        case _4081_OUTPUT2:
            res = this->_ands[1]->compute(AND_OUTPUT);
            break;
        case _4081_OUTPUT3:
            res = this->_ands[2]->compute(AND_OUTPUT);
            break;
        case _4081_OUTPUT4:
            res = this->_ands[3]->compute(AND_OUTPUT);
            break;
        default:
            res = nts::Tristate::Undefined;
            break;
    }
    this->_isProcessing = false;

    return res;
}

void nts::FourAnd::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4081_INPUT1_1, _4081_INPUT1_2, _4081_INPUT2_1, _4081_INPUT2_2,
                                _4081_INPUT3_1, _4081_INPUT3_2, _4081_INPUT4_1, _4081_INPUT4_2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
