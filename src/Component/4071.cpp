/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4071.cpp
*/

#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Or.hpp"
#include "4071.hpp"
#include <vector>

nts::FourOr::FourOr()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4071_N_PINS);
    this->_ors = std::vector<std::unique_ptr<IComponent>>(_4071_N_OR);

    std::vector<std::vector<std::size_t>> inputPins { {_4071_INPUT1_1, _4071_INPUT1_2}, {_4071_INPUT2_1, _4071_INPUT2_2}, {_4071_INPUT3_1, _4071_INPUT3_2}, {_4071_INPUT4_1, _4071_INPUT4_2} };
    std::vector<std::size_t> outputPins { _4071_OUTPUT1, _4071_OUTPUT2, _4071_OUTPUT3, _4071_OUTPUT4 };
    std::vector<std::size_t> andInputPins { OR_INPUT1, OR_INPUT2 };

    for (std::size_t i = 0; i < _4071_N_OR; i++) {
        this->_ors[i] = std::move(ComponentFactory::createComponent("or"));
        for (std::size_t j = 0; j < 2; j++)
            this->_ors[i]->setLink(andInputPins[j], *this, inputPins[i][j]);
        this->setLink(outputPins[i], *this->_ors[i].get(), OR_OUTPUT);
    }
}

nts::Tristate nts::FourOr::compute(std::size_t pin)
{
    if (pin > _4071_N_PINS || pin == _4071_VSS || pin == _4071_VDD || pin == 0)
        throw nts::OutOfRangeException();
    if (pin == _4071_INPUT1_1 ||
        pin == _4071_INPUT1_2 ||
        pin == _4071_INPUT2_1 ||
        pin == _4071_INPUT2_2 ||
        pin == _4071_INPUT3_1 ||
        pin == _4071_INPUT3_2 ||
        pin == _4071_INPUT4_1 ||
        pin == _4071_INPUT4_2)
        return getInputValue(this->pinLinks[pin - 1], this);
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();

    nts::Tristate res = nts::Tristate::Undefined;

    this->_isProcessing = true;
    switch (pin) {
        case _4071_OUTPUT1:
            res = this->_ors[0]->compute(AND_OUTPUT);
            break;
        case _4071_OUTPUT2:
            res = this->_ors[1]->compute(AND_OUTPUT);
            break;
        case _4071_OUTPUT3:
            res = this->_ors[2]->compute(AND_OUTPUT);
            break;
        case _4071_OUTPUT4:
            res = this->_ors[3]->compute(AND_OUTPUT);
            break;
    }

    this->_isProcessing = false;
    return res;
}

void nts::FourOr::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4071_INPUT1_1, _4071_INPUT1_2, _4071_INPUT2_1, _4071_INPUT2_2,
                                _4071_INPUT3_1, _4071_INPUT3_2, _4071_INPUT4_1, _4071_INPUT4_2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
