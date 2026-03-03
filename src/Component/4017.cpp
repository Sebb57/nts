
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4017.hpp"
#include "Not.hpp"

nts::Johnson::Johnson()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4017_N_PINS);
}

nts::Tristate nts::Johnson::compute(std::size_t pin)
{
    if (pin > _4017_N_PINS || pin == _4017_VSS || pin == _4017_VDD || pin == 0)
        throw nts::OutOfRangeException();

    if (pin == _4017_CARRY)
        return (this->active < 5) ? nts::Tristate::True : nts::Tristate::False;
    switch (pin) {
        case _4017_OUTPUT0:
            return (this->active == 0) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT1:
            return (this->active == 1) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT2:
            return (this->active == 2) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT3:
            return (this->active == 3) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT4:
            return (this->active == 4) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT5:
            return (this->active == 5) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT6:
            return (this->active == 6) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT7:
            return (this->active == 7) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT8:
            return (this->active == 8) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT9:
            return (this->active == 9) ? nts::Tristate::True : nts::Tristate::False;
        default:
            return nts::Tristate::Undefined;
    }
}

void nts::Johnson::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        return;
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4017_CLOCK_ENABLED, _4017_CLOCK, _4017_RESET };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);

    nts::Tristate clock = nts::getInputValue(this->pinLinks[_4017_CLOCK - 1], this);
    nts::Tristate reset = nts::getInputValue(this->pinLinks[_4017_RESET - 1], this);
    nts::Tristate enable = nts::getInputValue(this->pinLinks[_4017_CLOCK_ENABLED - 1], this);

    if (reset == nts::Tristate::True)
        this->active = 0;
    else if (enable == nts::Tristate::False && prevClock == nts::Tristate::False && clock == nts::Tristate::True)
        this->active = (this->active + 1) % 10;
    else if (enable == nts::Tristate::True && prevClock == nts::Tristate::True && clock == nts::Tristate::False)
        this->active = (this->active - 1) % 10;
    if (clock != Tristate::Undefined)
        this->prevClock = clock;

    this->_isProcessing = false;
    this->lastComputedTick = tick;
}
