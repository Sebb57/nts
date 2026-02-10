/*
** EPITECH PROJECT, 2026
** nts
** File description:
** AComponent.hpp
*/

#ifndef ACOMPONENT_HPP_
    #define ACOMPONENT_HPP_

#include "IComponent.hpp"
#include <memory>
#include <unordered_map>
#include <vector>

namespace nts {
    struct Link {
        enum LinkType {
            INPUT,
            OUTPUT,
            BIDIRECTIONAL
        };

        LinkType linkType;
        IComponent& component;
        std::size_t pin;
    };

    class AComponent : public IComponent {
        std::vector<std::unordered_map<std::size_t, std::unique_ptr<Link>>> pinLinks;
        std::vector<nts::Tristate> output;
        std::size_t computedTick = 0 - 1;

        public:
            virtual void simulate(std::size_t tick);
            virtual nts::Tristate compute(std::size_t pin) = 0;
            virtual void setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin);
            virtual void getLink(std::size_t pin);
    };
}

#endif /* ACOMPONENT_HPP_ */
