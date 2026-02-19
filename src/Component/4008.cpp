/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4008.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4008.hpp"
#include <vector>

nts::Adder::Adder()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4008_N_PINS);
}

static nts::Adder::AddStruct addBit(nts::Tristate a, nts::Tristate b, nts::Tristate carry)
{
    nts::Adder::AddStruct res {nts::Tristate::Undefined, nts::Tristate::Undefined};

    if (a == nts::Tristate::Undefined || b == nts::Tristate::Undefined || carry == nts::Tristate::Undefined)
        return res;

    if ((carry == nts::Tristate::False &&
        ((a == nts::Tristate::True && b == nts::Tristate::False) || (a == nts::Tristate::False && b == nts::Tristate::True))) ||
        (carry == nts::Tristate::True &&
        ((a == nts::Tristate::False && b == nts::Tristate::False) || (a == nts::Tristate::True && b == nts::Tristate::True))))
        res.res = nts::Tristate::True;
    else
        res.res = nts::Tristate::False;

    if ((carry == nts::Tristate::False && a == nts::Tristate::True && b == nts::Tristate::True) ||
        (carry == nts::Tristate::True && a == nts::Tristate::False && b == nts::Tristate::True) ||
        (carry == nts::Tristate::True && a == nts::Tristate::True && b == nts::Tristate::False) ||
        (carry == nts::Tristate::True && a == nts::Tristate::True && b == nts::Tristate::True))
        res.carry = nts::Tristate::True;
    else
        res.carry = nts::Tristate::False;

    return res;
}

nts::Tristate nts::Adder::compute(std::size_t pin)
{
    if (pin > _4008_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (pin != _4008_OUTPUTS1 &&
        pin != _4008_OUTPUTS2 &&
        pin != _4008_OUTPUTS3 &&
        pin != _4008_OUTPUTS4 &&
        pin != _4008_OUTPUTCO
    )
        return nts::Tristate::Undefined;
    this->_isProcessing = true;

    std::size_t inputsAPin[] = { _4008_INPUTA1, _4008_INPUTA2, _4008_INPUTA3, _4008_INPUTA4 };
    std::size_t inputsBPin[] = { _4008_INPUTB1, _4008_INPUTB2, _4008_INPUTB3, _4008_INPUTB4 };
    std::size_t outputsPin[] = { _4008_OUTPUTS1, _4008_OUTPUTS2, _4008_OUTPUTS3, _4008_OUTPUTS4 };

    nts::Tristate a = nts::Tristate::Undefined;
    nts::Tristate b = nts::Tristate::Undefined;
    nts::Tristate carry = nts::getInputValue(this->pinLinks[_4008_INPUTC1 - 1], this);
    nts::Adder::AddStruct addContext;

    for (int i = 0; i < 4; i++) {
        a = nts::getInputValue(this->pinLinks[inputsAPin[i] - 1], this);
        b = nts::getInputValue(this->pinLinks[inputsBPin[i] - 1], this);

        addContext = addBit(a, b, carry);
        if (pin == outputsPin[i]) {
            this->_isProcessing = false;
            return addContext.res;
        }
        carry = addContext.carry;
    }
    this->_isProcessing = false;
    return carry;
}

void nts::Adder::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4008_INPUTA1, _4008_INPUTA2, _4008_INPUTA3, _4008_INPUTA4,
                                _4008_INPUTB1, _4008_INPUTB2, _4008_INPUTB3, _4008_INPUTB4,
                                _4008_INPUTC1 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    this->lastComputedTick = tick;
}
