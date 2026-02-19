/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Logger.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Logger.hpp"
#include <fstream>
#include <vector>

nts::Logger::Logger()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(LOGGER_N_PINS);
}

void nts::Logger::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;
    this->lastComputedTick = tick;
    this->_isProcessing = true;

    std::size_t inputPins[] = { LOGGER_INPUT_INHIBIT, LOGGER_INPUTCL,
                                LOGGER_INPUTI1, LOGGER_INPUTI2, LOGGER_INPUTI4, LOGGER_INPUTI8,
                                LOGGER_INPUTI16, LOGGER_INPUTI32, LOGGER_INPUTI64, LOGGER_INPUTI128 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);
    this->_isProcessing = false;

    std::ofstream file;

    nts::Tristate inhibit = getInputValue(this->pinLinks[LOGGER_INPUT_INHIBIT - 1], this);
    if (inhibit) {
        this->_isProcessing = false;
        return;
    }

    nts::Tristate clock = getInputValue(this->pinLinks[LOGGER_INPUTCL - 1], this);
    if (!(this->_prevClock == Tristate::False && clock == Tristate::True)) {
        this->_prevClock = clock;
        this->_isProcessing = false;
        return;
    }
    this->_prevClock = clock;

    file.open("log.bin", std::ios_base::app);
    if (!file)
        throw CantOpenLoggerFileException();

    std::size_t inputsPin[] = { LOGGER_INPUTI1, LOGGER_INPUTI2, LOGGER_INPUTI4, LOGGER_INPUTI8,
                                LOGGER_INPUTI16, LOGGER_INPUTI32, LOGGER_INPUTI64, LOGGER_INPUTI128 };
    nts::Tristate cBit = nts::Tristate::Undefined;
    char c = 0;

    for (int i = 0; i < 8; i++) {
        cBit = nts::getInputValue(this->pinLinks[inputsPin[i] - 1], this);
        if (cBit == nts::Tristate::Undefined) {
            file.close();
            this->_isProcessing = false;
            return;
        }
        if (cBit == nts::Tristate::True)
            c += 1 << i;
    }

    file.put(c);
    file.close();
    this->_isProcessing = false;
}

nts::Tristate nts::Logger::compute(std::size_t pin)
{
    if (pin > LOGGER_N_PINS || pin == 0)
        throw nts::OutOfRangeException();
    return nts::Tristate::Undefined;
}
