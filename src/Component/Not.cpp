#include "Not.hpp"
#include "IComponent.hpp"


nts::Tristate nts::Not::compute(std::size_t pin)
{
    std::vector<Link> input = getLink(pin);
    nts::Tristate value = input[0].component.compute(input[0].pin);
    switch (value) {
        case nts::True:
            return nts::False;
        case nts::False:
            return nts::True;
        case nts::Undefined:
            return nts::Undefined;
    }
}
