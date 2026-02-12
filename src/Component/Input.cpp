#include "Input.hpp"

nts::Input::Input()
{
    this->pinLinks = std::vector<std::vector<nts::Link>>(INPUT_N_PINS);
}

nts::Tristate nts::Input::compute(std::size_t pin)
{
    if (pin > INPUT_N_PINS)
        throw nts::OutOfRangeException();

    return this->state;
}
