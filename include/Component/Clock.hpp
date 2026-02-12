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

namespace nts{
    class Clock : public nts::AComponent {
        nts::Tristate state = Undefined;
        nts::Tristate nextState = Undefined;

        public:
        nts::Tristate compute(std::size_t pin) final {(void) pin; return this->state;};
        void setState(nts::Tristate newState) {this->state = newState;}
            void simulate(std::size_t tick) final;
    };
}

#endif /* CLOCK_HPP_ */
