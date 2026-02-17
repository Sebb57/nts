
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
    nts::Tristate clock = this->pins[_4017_CLOCK - 1];  
    nts::Tristate reset = this->pins[_4017_RESET - 1];
    this->clockEnabled = this->pins[_4017_CLOCK_ENABLED - 1];
    if (reset == nts::Tristate::True) {
        for (size_t i = 0; i < 10; i++)
            this->pins[i] = (i == 0) ? nts::Tristate::True : nts::Tristate::False;
        return;
    }
    if (this->clockEnabled != nts::Tristate::True)
        return;

    if (nts::Not::NotOperation(clock) == nts::Tristate::False && clock == nts::Tristate::True) {
        nts::Tristate temp[10];
        for (size_t i = 0; i < 10; i++)
            temp[i] = this->pins[i];
        for (size_t i = 9; i > 0; i--)
            this->pins[i] = temp[i-1];
        this->pins[0] = temp[9];
    }
    this->Q0 = this->pins[0];
    this->Q1 = this->pins[1];
    this->Q2 = this->pins[2];
    this->Q3 = this->pins[3];
    this->Q4 = this->pins[4];
    this->Q5 = this->pins[5];
    this->Q6 = this->pins[6];
    this->Q7 = this->pins[7];
    this->Q8 = this->pins[8];
    this->Q9 = this->pins[9];
}

nts::Tristate nts::Johnson::compute(std::size_t pin)
{
    if (pin > _4017_N_PINS || pin == _4017_VSS || pin == _4017_VDD)
        throw nts::OutOfRangeException();
    switch (pin) {
        case _4017_OUTPUT0:
            return this->Q0;
        case _4017_OUTPUT1:
            return this->Q1;
        case _4017_OUTPUT2:
            return this->Q2;
        case _4017_OUTPUT3:
            return this->Q3;
        case _4017_OUTPUT4:
            return this->Q4;
        case _4017_OUTPUT5:
            return this->Q5;
        case _4017_OUTPUT6:
            return this->Q6;
        case _4017_OUTPUT7:
            return this->Q7;
        case _4017_OUTPUT8:
            return this->Q8;
        case _4017_OUTPUT9:
            return this->Q9;
        default:
            return nts::Tristate::Undefined;
    }
}
