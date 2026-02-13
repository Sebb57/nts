#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Nor.hpp"
#include "4001.hpp"
#include <vector>

nts::FourNor::FourNor()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(_4001_N_PINS);
    for (int i = 0; i < _4001_N_NOR; i++) {
        this->norArray.push_back(std::make_unique<nts::Nor>());
    }
}

nts::Tristate nts::FourNor::compute(std::size_t pin)
{
    if (pin > _4001_N_PINS || pin == _4001_VSS)
        throw nts::OutOfRangeException();
    if (pin != _4001_OUTPUT1 || 
        pin != _4001_OUTPUT2 ||
        pin != _4001_OUTPUT3 ||
        pin != _4001_OUTPUT4
    )
        return nts::Tristate::Undefined;

    switch (pin) {
        case _4001_OUTPUT1:
            this->norArray[0]->setLink(_4001_INPUT1_1, this->pinLinks[0][NOR_OUTPUT - 1].component, NOR_INPUT1);
            this->norArray[0]->setLink(_4001_INPUT1_2, this->pinLinks[1][NOR_OUTPUT - 1].component, NOR_INPUT2);
            return nts::True;
            return this->norArray[0].get()->compute(NOR_OUTPUT);
        case _4001_OUTPUT2:
            this->norArray[1]->setLink(_4001_INPUT2_1, this->pinLinks[0][0].component, NOR_INPUT1);
            this->norArray[1]->setLink(_4001_INPUT2_2, this->pinLinks[1][0].component, NOR_INPUT2);
            return this->norArray[1].get()->compute(NOR_OUTPUT);
        case _4001_OUTPUT3:
            this->norArray[2]->setLink(_4001_INPUT3_1, this->pinLinks[0][0].component, NOR_INPUT1);
            this->norArray[2]->setLink(_4001_INPUT3_2, this->pinLinks[1][0].component, NOR_INPUT2);
            return this->norArray[2].get()->compute(NOR_OUTPUT);
        case _4001_OUTPUT4:
            this->norArray[3]->setLink(_4001_INPUT4_1, this->pinLinks[0][0].component, NOR_INPUT1);
            this->norArray[3]->setLink(_4001_INPUT4_2, this->pinLinks[1][0].component, NOR_INPUT2);
            return this->norArray[3].get()->compute(NOR_OUTPUT);
        default:
            return nts::Tristate::Undefined; 
    }
}
