/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4001.cpp
*/

#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Nor.hpp"
#include "4001.hpp"
#include <vector>

nts::FourNor::FourNor()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4001_N_PINS);
    this->_nors = std::vector<std::unique_ptr<IComponent>>(_4001_N_NOR);

    std::vector<std::vector<std::size_t>> inputPins { {_4001_INPUT1_1, _4001_INPUT1_2}, {_4001_INPUT2_1, _4001_INPUT2_2}, {_4001_INPUT3_1, _4001_INPUT3_2}, {_4001_INPUT4_1, _4001_INPUT4_2} };
    std::vector<std::size_t> outputPins { _4001_OUTPUT1, _4001_OUTPUT2, _4001_OUTPUT3, _4001_OUTPUT4 };
    std::vector<std::size_t> andInputPins { NOR_INPUT1, NOR_INPUT2 };

    for (std::size_t i = 0; i < _4001_N_NOR; i++) {
        this->_nors[i] = std::move(ComponentFactory::createComponent("nor"));
        for (std::size_t j = 0; j < 2; j++)
            this->_nors[i]->setLink(andInputPins[j], *this, inputPins[i][j]);
        this->setLink(outputPins[i], *this->_nors[i].get(), NOR_OUTPUT);
    }
}

nts::Tristate nts::FourNor::compute(std::size_t pin)
{
    if (pin > _4001_N_PINS || pin == _4001_VSS || pin == _4001_VDD || pin == 0)
        throw nts::OutOfRangeException();
    if (pin == _4001_INPUT1_1 ||
        pin == _4001_INPUT1_2 ||
        pin == _4001_INPUT2_1 ||
        pin == _4001_INPUT2_2 ||
        pin == _4001_INPUT3_1 ||
        pin == _4001_INPUT3_2 ||
        pin == _4001_INPUT4_1 ||
        pin == _4001_INPUT4_2)
        return getInputValue(this->pinLinks[pin - 1], this);
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();

    nts::Tristate res = nts::Tristate::Undefined;

    this->_isProcessing = true;
    switch (pin) {
        case _4001_OUTPUT1:
            res = this->_nors[0]->compute(NOR_OUTPUT);
            break;
        case _4001_OUTPUT2:
            res = this->_nors[1]->compute(NOR_OUTPUT);
            break;
        case _4001_OUTPUT3:
            res = this->_nors[2]->compute(NOR_OUTPUT);
            break;
        case _4001_OUTPUT4:
            res = this->_nors[3]->compute(NOR_OUTPUT);
            break;
    }
    
    this->_isProcessing = false;
    return res;
}

void nts::FourNor::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4001_INPUT1_1, _4001_INPUT1_2, _4001_INPUT2_1, _4001_INPUT2_2,
                                _4001_INPUT3_1, _4001_INPUT3_2, _4001_INPUT4_1, _4001_INPUT4_2 };
    this->_isProcessing = true;

    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
