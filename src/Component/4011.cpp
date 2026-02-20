/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4011.cpp
*/

#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include "Nand.hpp"
#include "NanoTekSpice.hpp"
#include "4011.hpp"
#include <vector>

nts::FourNand::FourNand()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4011_N_PINS);
    this->_nands = std::vector<std::unique_ptr<IComponent>>(_4011_N_NAND);

    std::vector<std::vector<std::size_t>> inputPins { {_4011_INPUT1_1, _4011_INPUT1_2}, {_4011_INPUT2_1, _4011_INPUT2_2}, {_4011_INPUT3_1, _4011_INPUT3_2}, {_4011_INPUT4_1, _4011_INPUT4_2} };
    std::vector<std::size_t> outputPins { _4011_OUTPUT1, _4011_OUTPUT2, _4011_OUTPUT3, _4011_OUTPUT4 };
    std::vector<std::size_t> andInputPins { NAND_INPUT1, NAND_INPUT2 };

    for (std::size_t i = 0; i < _4011_N_NAND; i++) {
        this->_nands[i] = std::move(ComponentFactory::createComponent("nand"));
        for (std::size_t j = 0; j < 2; j++)
            this->_nands[i]->setLink(andInputPins[j], *this, inputPins[i][j]);
        this->setLink(outputPins[i], *this->_nands[i].get(), NAND_OUTPUT);
    }
}

nts::Tristate nts::FourNand::compute(std::size_t pin)
{
    if (pin > _4011_N_PINS || pin == _4011_VSS || pin == _4011_VDD || pin == 0)
        throw nts::OutOfRangeException();
    if (pin == _4011_INPUT1_1 ||
        pin == _4011_INPUT1_2 ||
        pin == _4011_INPUT2_1 ||
        pin == _4011_INPUT2_2 ||
        pin == _4011_INPUT3_1 ||
        pin == _4011_INPUT3_2 ||
        pin == _4011_INPUT4_1 ||
        pin == _4011_INPUT4_2)
        return getInputValue(this->pinLinks[pin - 1], this);
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    this->_isProcessing = true;

    nts::Tristate res = nts::Tristate::Undefined;

    switch (pin) {
        case _4011_OUTPUT1:
            res = this->_nands[0]->compute(AND_OUTPUT);
            break;
        case _4011_OUTPUT2:
            res = this->_nands[1]->compute(AND_OUTPUT);
            break;
        case _4011_OUTPUT3:
            res = this->_nands[2]->compute(AND_OUTPUT);
            break;
        case _4011_OUTPUT4:
            res = this->_nands[3]->compute(AND_OUTPUT);
            break;
    }

    this->_isProcessing = false;
    return res;
}

void nts::FourNand::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4011_INPUT1_1, _4011_INPUT1_2, _4011_INPUT2_1, _4011_INPUT2_2,
                                _4011_INPUT3_1, _4011_INPUT3_2, _4011_INPUT4_1, _4011_INPUT4_2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
