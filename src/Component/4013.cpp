#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4013.hpp"
#include "Not.hpp"

nts::FlipFlop::FlipFlop()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4013_N_PINS);
}

void nts::FlipFlop::setData(nts::Tristate& q, nts::Tristate& qb, nts::Tristate prevClock, nts::Tristate currClock, nts::Tristate reset, nts::Tristate set, nts::Tristate data)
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
    if (prevClock == nts::False && currClock == nts::True) {
        q = data;
        qb = nts::Not::NotOperation(data);
    }
}

nts::Tristate nts::FlipFlop::compute(std::size_t pin)
{
    if (pin > _4013_N_PINS || pin == 0)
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

void nts::FlipFlop::simulate(std::size_t tick)
{
    if (this->_isProcessing)
        throw nts::InfiniteLoopException();
    if (this->lastComputedTick == tick)
        return;

    std::size_t inputPins[] = { _4013_CLOCK1, _4013_CLOCK2, _4013_RESET1, _4013_RESET2,
                                _4013_SET1, _4013_SET2, _4013_DATA1, _4013_DATA2 };

    this->_isProcessing = true;
    for (std::size_t inputPin: inputPins)
        for (auto link: this->pinLinks[inputPin - 1])
            link.component.simulate(tick);

    nts::Tristate clock1 = nts::getInputValue(this->pinLinks[_4013_CLOCK1 - 1], this);
    nts::Tristate reset1 = nts::getInputValue(this->pinLinks[_4013_RESET1 - 1], this);
    nts::Tristate set1 = nts::getInputValue(this->pinLinks[_4013_SET1 - 1], this);
    nts::Tristate data1 = nts::getInputValue(this->pinLinks[_4013_DATA1 - 1], this);
    setData(this->Q1, this->QB1, this->_prevClock1, clock1, reset1, set1, data1);

    nts::Tristate clock2 = nts::getInputValue(this->pinLinks[_4013_CLOCK2 - 1], this);
    nts::Tristate reset2 = nts::getInputValue(this->pinLinks[_4013_RESET2 - 1], this);
    nts::Tristate set2 = nts::getInputValue(this->pinLinks[_4013_SET2 - 1], this);
    nts::Tristate data2 = nts::getInputValue(this->pinLinks[_4013_DATA2 - 1], this);
    setData(this->Q2, this->QB2, this->_prevClock2, clock2, reset2, set2, data2);
    
    this->_isProcessing = false;
    this->_prevClock1 = clock1;
    this->_prevClock2 = clock2;
    this->lastComputedTick = tick;
}
