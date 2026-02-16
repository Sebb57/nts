#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "4081.hpp"
#include <vector>

nts::FourAnd::FourAnd()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4081_N_PINS);
}

nts::Tristate nts::FourAnd::compute(std::size_t pin)
{
    if (pin > _4081_N_PINS || pin == _4081_VSS)
    throw nts::OutOfRangeException();
    if (pin != _4081_OUTPUT1 &&
        pin != _4081_OUTPUT2 &&
        pin != _4081_OUTPUT3 &&
        pin != _4081_OUTPUT4
    )
        return nts::Tristate::Undefined;

    nts::Tristate value1 = nts::Tristate::Undefined;
    nts::Tristate value2 = nts::Tristate::Undefined;

    switch (pin) {
        case _4081_OUTPUT1:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT1_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT1_2 - 1]);
            break;
        case _4081_OUTPUT2:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT2_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT2_2 - 1]);
            break;
        case _4081_OUTPUT3:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT3_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT3_2 - 1]);
            break;
        case _4081_OUTPUT4:
            value1 = nts::getInputValue(this->pinLinks[_4081_INPUT4_1 - 1]);
            value2 = nts::getInputValue(this->pinLinks[_4081_INPUT4_2 - 1]);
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
        return nts::Tristate::True;
    if (value1 == nts::Tristate::False && value2 == nts::Tristate::False)
        return nts::Tristate::False;
    return nts::Tristate::Undefined;
}
