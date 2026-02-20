/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4069.cpp
*/

#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Not.hpp"
#include "4069.hpp"
#include <vector>

nts::SixNot::SixNot()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4069_N_PINS);
    this->_nots = std::vector<std::unique_ptr<IComponent>>(_4069_N_NOT);

    std::vector<std::size_t> inputPins { _4069_INPUT1, _4069_INPUT2, _4069_INPUT3, _4069_INPUT4, _4069_INPUT5, _4069_INPUT6 };
    std::vector<std::size_t> outputPins { _4069_OUTPUT1, _4069_OUTPUT2, _4069_OUTPUT3, _4069_OUTPUT4, _4069_OUTPUT5, _4069_OUTPUT6 };

    for (std::size_t i = 0; i < _4069_N_NOT; i++) {
        this->_nots[i] = std::move(ComponentFactory::createComponent("not"));
        this->_nots[i]->setLink(NOT_INPUT, *this, inputPins[i]);
        this->setLink(outputPins[i], *this->_nots[i].get(), NOT_OUTPUT);
    }
}

nts::Tristate nts::SixNot::compute(std::size_t pin)
{
    if (pin > _4069_N_PINS || pin == _4069_VSS || pin == _4069_VDD || pin == 0)
        throw nts::OutOfRangeException();
    if (pin == _4069_INPUT1 ||
        pin == _4069_INPUT2 ||
        pin == _4069_INPUT3 ||
        pin == _4069_INPUT4 ||
        pin == _4069_INPUT5 ||
        pin == _4069_INPUT6)
        return getInputValue(this->pinLinks[pin - 1], this);
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    this->_isProcessing = true;

    nts::Tristate res = nts::Tristate::Undefined;

    switch (pin) {
        case _4069_OUTPUT1:
            res = this->_nots[0]->compute(NOT_OUTPUT);
            break;
        case _4069_OUTPUT2:
            res = this->_nots[1]->compute(NOT_OUTPUT);
            break;
        case _4069_OUTPUT3:
            res = this->_nots[2]->compute(NOT_OUTPUT);
            break;
        case _4069_OUTPUT4:
            res = this->_nots[3]->compute(NOT_OUTPUT);
            break;
        case _4069_OUTPUT5:
            res = this->_nots[4]->compute(NOT_OUTPUT);
            break;
        case _4069_OUTPUT6:
            res = this->_nots[5]->compute(NOT_OUTPUT);
            break;
    }

    this->_isProcessing = false;
    return res;
}

void nts::SixNot::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4069_INPUT1, _4069_INPUT2, _4069_INPUT3, _4069_INPUT4, _4069_INPUT5, _4069_INPUT6 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
