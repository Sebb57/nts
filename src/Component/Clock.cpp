#include "Clock.hpp"
#include "IComponent.hpp"

void nts::Clock::simulate(std::size_t tick)
{
    (void) tick;
    this->previousState = this->state;
    switch (this->previousState) {
        case nts::True:
            this->state = nts::False;
            break;
        case nts::False:
            this->state = nts::False;
            break;
        default:
            this->state = nts::Undefined;
            break;
    }
}
