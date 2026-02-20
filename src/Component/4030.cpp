/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4030.cpp
*/

#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Xor.hpp"
#include "4030.hpp"
#include <vector>

nts::FourXor::FourXor()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4030_N_PINS);
    this->_xors = std::vector<std::unique_ptr<IComponent>>(_4030_N_XOR);

    std::vector<std::vector<std::size_t>> inputPins { {_4030_INPUT1_1, _4030_INPUT1_2}, {_4030_INPUT2_1, _4030_INPUT2_2}, {_4030_INPUT3_1, _4030_INPUT3_2}, {_4030_INPUT4_1, _4030_INPUT4_2} };
    std::vector<std::size_t> outputPins { _4030_OUTPUT1, _4030_OUTPUT2, _4030_OUTPUT3, _4030_OUTPUT4 };
    std::vector<std::size_t> andInputPins { XOR_INPUT1, XOR_INPUT2 };

    for (std::size_t i = 0; i < _4030_N_XOR; i++) {
        this->_xors[i] = std::move(ComponentFactory::createComponent("xor"));
        for (std::size_t j = 0; j < 2; j++)
            this->_xors[i]->setLink(andInputPins[j], *this, inputPins[i][j]);
        this->setLink(outputPins[i], *this->_xors[i].get(), XOR_OUTPUT);
    }
}

nts::Tristate nts::FourXor::compute(std::size_t pin)
{
    if (pin > _4030_N_PINS || pin == _4030_VSS || pin == _4030_VDD || pin == 0)
        throw nts::OutOfRangeException();
    if (pin == _4030_INPUT1_1 ||
        pin == _4030_INPUT1_2 ||
        pin == _4030_INPUT2_1 ||
        pin == _4030_INPUT2_2 ||
        pin == _4030_INPUT3_1 ||
        pin == _4030_INPUT3_2 ||
        pin == _4030_INPUT4_1 ||
        pin == _4030_INPUT4_2)
        return getInputValue(this->pinLinks[pin - 1], this);
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();

    nts::Tristate res = nts::Tristate::Undefined;

    this->_isProcessing = true;
    switch (pin) {
        case _4030_OUTPUT1:
            res = this->_xors[0]->compute(AND_OUTPUT);
            break;
        case _4030_OUTPUT2:
            res = this->_xors[1]->compute(AND_OUTPUT);
            break;
        case _4030_OUTPUT3:
            res = this->_xors[2]->compute(AND_OUTPUT);
            break;
        case _4030_OUTPUT4:
            res = this->_xors[3]->compute(AND_OUTPUT);
            break;
    }

    this->_isProcessing = false;
    return res;
}

void nts::FourXor::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4030_INPUT1_1, _4030_INPUT1_2, _4030_INPUT2_1, _4030_INPUT2_2,
                                _4030_INPUT3_1, _4030_INPUT3_2, _4030_INPUT4_1, _4030_INPUT4_2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
