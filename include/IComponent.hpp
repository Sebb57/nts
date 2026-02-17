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

    std::ostream& operator<<(std::ostream& s, const nts::Tristate& tristate);

    class IComponent;

    struct Link {
        IComponent& component;
        std::size_t pin;
    };

    class IComponent {
        public:
            virtual ~IComponent() = default;
            virtual nts::Tristate compute(std::size_t pin) = 0;
            virtual void setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin) = 0;
            virtual void simulate() = 0;
            virtual void updateState() = 0;
    };
}

#endif /* ICOMPONENT_HPP_ */
