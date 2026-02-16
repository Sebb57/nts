#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Nor.hpp"
#include "4001.hpp"
#include <vector>

nts::FourNor::FourNor()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4001_N_PINS);
}

nts::Tristate nts::FourNor::compute(std::size_t pin)
{
    if (pin > _4001_N_PINS || pin == _4001_VSS)
    throw nts::OutOfRangeException();
    if (pin != _4001_OUTPUT1 &&
        pin != _4001_OUTPUT2 &&
        pin != _4001_OUTPUT3 &&
        pin != _4001_OUTPUT4
    )
        return nts::Tristate::Undefined;

    nts::Tristate value1 = nts::Tristate::Undefined;
    nts::Tristate value2 = nts::Tristate::Undefined;

    switch (pin) {
        case _4001_OUTPUT1:
            value1 = nts::getInputValue(this->pinLinks[_4001_INPUT1_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4001_INPUT1_2 - 1]);
            break;
        case _4001_OUTPUT2:
            value1 = nts::getInputValue(this->pinLinks[_4001_INPUT2_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4001_INPUT2_2 - 1]);
            break;
        case _4001_OUTPUT3:
            value1 = nts::getInputValue(this->pinLinks[_4001_INPUT3_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4001_INPUT3_2 - 1]);
            break;
        case _4001_OUTPUT4:
            value1 = nts::getInputValue(this->pinLinks[_4001_INPUT4_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4001_INPUT4_2 - 1]);
            break;
        default:
            return nts::Tristate::Undefined;
    }

    if ((value1 == nts::Tristate::True && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::False) || 
        (value1 == nts::Tristate::False && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::Undefined && value2 == nts::Tristate::True) ||
        (value1 == nts::Tristate::True && value2 == nts::Tristate::Undefined)
    )
        return nts::Tristate::False;
    if (value1 == nts::Tristate::False && value2 == nts::Tristate::False)
        return nts::Tristate::True;
    return nts::Tristate::Undefined;
}
