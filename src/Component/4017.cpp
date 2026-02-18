
#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4017.hpp"
#include "Not.hpp"

nts::Johnson::Johnson()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4017_N_PINS);
}


void nts::Johnson::simulate()
{
    nts::Tristate clock = nts::getInputValue(this->pinLinks[_4017_CLOCK - 1], this);
    nts::Tristate reset = nts::getInputValue(this->pinLinks[_4017_RESET - 1], this);
    nts::Tristate enable = nts::getInputValue(this->pinLinks[_4017_CLOCK_ENABLED - 1], this);

    if (reset == nts::Tristate::True)
        active = 0;
    else if (enable == nts::Tristate::False && prevClock == nts::Tristate::False && clock == nts::Tristate::True)
        active = (active + 1) % 10;
    this->prevClock = clock;
}


nts::Tristate nts::Johnson::compute(std::size_t pin)
{
    if (pin > _4017_N_PINS || pin == _4017_VSS || pin == _4017_VDD)
        throw nts::OutOfRangeException();

    if (pin == _4017_CARRY)
        return (active < 5) ? nts::Tristate::True : nts::Tristate::False;
    switch (pin) {
        case _4017_OUTPUT0:
            return (active == 0) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT1:
            return (active == 1) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT2:
            return (active == 2) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT3:
            return (active == 3) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT4:
            return (active == 4) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT5:
            return (active == 5) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT6:
            return (active == 6) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT7:
            return (active == 7) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT8:
            return (active == 8) ? nts::Tristate::True : nts::Tristate::False;
        case _4017_OUTPUT9:
            return (active == 9) ? nts::Tristate::True : nts::Tristate::False;
        default:
            return nts::Tristate::Undefined;
    }
}

