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
        nts::Tristate previousState = Undefined;

        public:
            nts::Tristate compute(std::size_t pin) final {(void) pin; return this->state;};
            void simulate(std::size_t tick) final;
            void updateState(nts::Tristate newState) {this->state = newState;}
    };
}

#endif /* CLOCK_HPP_ */
