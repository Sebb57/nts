/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Clock.hpp
*/

#ifndef CLOCK_HPP_
    #define CLOCK_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include "Input.hpp"

    #define CLOCK_N_PINS 1

namespace nts{
    class Clock : public AComponent {
        nts::Tristate _state = Undefined;
        nts::Tristate _nextState = Undefined;

        public:
            Clock();
            nts::Tristate compute(std::size_t pin) final;
            void setState(nts::Tristate newState) {this->_nextState = newState;}
            void simulate() final;
            void updateState() final;
    };
    std::ostream& operator<<(std::ostream& s, Clock& i);
}

#endif /* CLOCK_HPP_ */
