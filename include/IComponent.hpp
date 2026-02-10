/*
** EPITECH PROJECT, 2026
** nts
** File description:
** IComponent.hpp
*/

#ifndef ICOMPONENT_HPP_
    #define ICOMPONENT_HPP_

#include <iostream>

namespace nts {
    enum Tristate {
        Undefined = (-true),
        True = true,
        False = false
    };

    class IComponent;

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

    class IComponent {
        public:
            virtual ~IComponent() = default;
            virtual void simulate(std::size_t tick) = 0;
            virtual nts::Tristate compute(std::size_t pin) = 0;
            virtual void setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin, Link::LinkType linkType) = 0;
    };
}

#endif /* ICOMPONENT_HPP_ */
