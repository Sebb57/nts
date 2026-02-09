/*
** EPITECH PROJECT, 2026
** nts
** File description:
** AComponent.hpp
*/

#ifndef ACOMPONENT_HPP_
    #define ACOMPONENT_HPP_

#include "IComponent.hpp"
#include <vector>
#include <tuple>
#include <memory>

namespace nts {
    typedef std::tuple<IComponent&, std::size_t> pinLink;

    class AComponent : public IComponent {
        std::vector<std::unique_ptr<pinLink>> pinLinks;
        std::vector<nts::Tristate> output;
        public:
            virtual void simulate(std::size_t tick);
            virtual nts::Tristate compute(std::size_t pin) = 0;
            virtual void setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin);
            virtual void getLink(std::size_t pin);
    };
}

#endif /* ACOMPONENT_HPP_ */
