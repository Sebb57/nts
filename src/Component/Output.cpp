#include "Output.hpp"
#include "NanoTekSpice.hpp"

nts::Output::Output()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(OUTPUT_N_PINS);
}

nts::Tristate nts::Output::compute(std::size_t pin)
{
    if (pin > OUTPUT_N_PINS)
        throw nts::OutOfRangeException();
    return nts::getInputValue(this->pinLinks[OUTPUT_INPUT]);
}
