/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4094.cpp
*/

#include "4094.hpp"
#include "NanoTekSpice.hpp"

nts::ShiftRegister::ShiftRegister()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4094_N_PINS);
}

nts::Tristate nts::ShiftRegister::compute(std::size_t pin)
{
    if (pin > _4094_N_PINS || pin == _4094_VSS || pin == _4094_VDD)
        throw nts::OutOfRangeException();

    this->_isProcessing = true;
    nts::Tristate outputEnable = nts::getInputValue(this->pinLinks[_4094_OUTPUT_ENABLE - 1], this);
    this->_isProcessing = false;

    if (pin == _4094_QS)
        return (this->_shiftReg & 1) ? nts::Tristate::True : nts::Tristate::False;
    if (pin == _4094_QPS)
        return (this->_prevShiftReg & 1) ? nts::Tristate::True : nts::Tristate::False;
    if (outputEnable == nts::Tristate::False)
        return nts::Tristate::Undefined;

    int bitIndex = -1;
    int outputPins[] = {
        _4094_Q1,
        _4094_Q2,
        _4094_Q3,
        _4094_Q4,
        _4094_Q5,
        _4094_Q6,
        _4094_Q7,
        _4094_Q8,
    };
    for (int i = 0; i < sizeof(outputPins) ; i++) {
        if (outputPins[i] == pin)
            bitIndex = i;
    }

    if ((this->_storageReg >> bitIndex) & 1) 
        return nts::Tristate::True;
    return nts::Tristate::False;
}

void nts::ShiftRegister::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        return;
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4094_CLOCK, _4094_DATA };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);

    nts::Tristate clock = nts::getInputValue(this->pinLinks[_4094_CLOCK - 1], this);
    nts::Tristate data = nts::getInputValue(this->pinLinks[_4094_DATA - 1], this);
    nts::Tristate strobe = nts::getInputValue(this->pinLinks[_4094_STROBE - 1], this);

    if (this->_prevClock == nts::Tristate::False && clock == nts::Tristate::True) {
        this->_prevShiftReg = this->_shiftReg;

        if (data == nts::Tristate::True)
            this->_shiftReg |= (1 << 7);
        else
            this->_shiftReg &= ~(1 << 7);
        if (strobe == nts::Tristate::True)
            this->_storageReg = this->_shiftReg;
    }
    if (strobe == nts::Tristate::True)
        this->_storageReg = this->_shiftReg;

    this->_prevClock = clock;
    this->lastComputedTick = tick;
    this->_isProcessing = false;
}
