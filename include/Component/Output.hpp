/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Output.hpp
*/

#ifndef OUTPUT_HPP_
    #define OUTPUT_HPP_

#include "AComponent.hpp"

namespace nts {
    class Output : public nts::AComponent {
        nts::Tristate state = nts::Undefined;
        public:
            Output() = default;
            ~Output() = default;
            nts::Tristate compute(std::size_t pin) final {(void) pin; return this->state;};
            void simulate(std::size_t tick) final {(void) tick;};
            void updateState(nts::Tristate newState) {this->state = newState;}
        };
}

#endif /* OUTPUT_HPP_ */
