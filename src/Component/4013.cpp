#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4013.hpp"
#include "Not.hpp"

nts::FlipFlop::FlipFlop()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4013_N_PINS);
}

void nts::FlipFlop::setData(nts::Tristate& q, nts::Tristate& qb, nts::Tristate clock, nts::Tristate reset, nts::Tristate set, nts::Tristate data)
{
    if (reset == nts::True && set == nts::False) {
        q = nts::False;
        qb = nts::True;
        return;
    }
    if (set == nts::True && reset == nts::False) {
        q = nts::True;
        qb = nts::False;
        return;
    }
    if (set == nts::True && reset == nts::True) {
        q = nts::True;
        qb = nts::True; 
        return;
    }
    if (Not::NotOperation(clock) == nts::False && clock == nts::True) {
        q = data;
        qb = nts::Not::NotOperation(data);
    }
}

void nts::FlipFlop::simulate()
{
    nts::Tristate clock1 = nts::getInputValue(this->pinLinks[_4013_CLOCK1 - 1], this);
    nts::Tristate reset1 = nts::getInputValue(this->pinLinks[_4013_RESET1 - 1], this);
    nts::Tristate set1 = nts::getInputValue(this->pinLinks[_4013_SET1 - 1], this);
    nts::Tristate data1 = nts::getInputValue(this->pinLinks[_4013_DATA1 - 1], this);
    setData(this->Q1, this->QB1, clock1, reset1, set1, data1);

    nts::Tristate clock2 = nts::getInputValue(this->pinLinks[_4013_CLOCK2 - 1], this);
    nts::Tristate reset2 = nts::getInputValue(this->pinLinks[_4013_RESET2 - 1], this);
    nts::Tristate set2 = nts::getInputValue(this->pinLinks[_4013_SET2 - 1], this);
    nts::Tristate data2 = nts::getInputValue(this->pinLinks[_4013_DATA2 - 1], this);
    setData(this->Q2, this->QB2, clock2, reset2, set2, data2);
}

nts::Tristate nts::FlipFlop::compute(std::size_t pin)
{
    if (pin > _4013_N_PINS || pin == _4013_VSS)
        throw nts::OutOfRangeException();
    switch (pin) {
        case _4013_Q1:
            return this->Q1;
        case _4013_QB1:
            return this->QB1;
        case _4013_Q2:
            return this->Q2;
        case _4013_QB2:
            return this->QB2;
        default:
            return nts::Tristate::Undefined;
    }
}
