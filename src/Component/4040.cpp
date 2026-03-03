#include "4040.hpp"
#include "NanoTekSpice.hpp"

nts::Counter::Counter()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4040_N_PINS);
}

nts::Tristate nts::Counter::compute(std::size_t pin)
{
    if (pin > _4040_N_PINS || pin == _4040_VSS || pin == _4040_VDD)
        throw nts::OutOfRangeException();

    int bitIndex = -1;
    int outputPins[] = {
        _4040_OUTPUT0,
        _4040_OUTPUT1,
        _4040_OUTPUT2,
        _4040_OUTPUT3,
        _4040_OUTPUT4,
        _4040_OUTPUT5,
        _4040_OUTPUT6,
        _4040_OUTPUT7,
        _4040_OUTPUT8,
        _4040_OUTPUT9,
        _4040_OUTPUT10,
        _4040_OUTPUT11,
    };
    for (int i = 0; i < _4040_N_PINS; i++) {
        if (outputPins[i] == pin)
            bitIndex = i;
    }

    if ((_counterState >> bitIndex) & 1)
        return nts::Tristate::True;
    return nts::Tristate::False;
}

void nts::Counter::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        return;
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4040_CLOCK, _4040_RESET };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);

    nts::Tristate clock = nts::getInputValue(this->pinLinks[_4040_CLOCK - 1], this);
    nts::Tristate reset = nts::getInputValue(this->pinLinks[_4040_RESET - 1], this);

    if (reset == nts::Tristate::True) {
        _counterState = 0;
    } else if (this->_prevClock == nts::Tristate::True && clock == nts::Tristate::False) {
        _counterState = (_counterState + 1) % 4096;
    }
    if (clock != Tristate::Undefined)
        this->_prevClock = clock;
    this->lastComputedTick = tick;
    this->_isProcessing = false;
}
