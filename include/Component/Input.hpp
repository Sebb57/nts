/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Input.hpp
*/

#ifndef INPUT_HPP_
    #define INPUT_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"

namespace nts {
    class Input : public nts::AComponent {
        nts::Tristate state = nts::Undefined;
        public:
            Input() = default;
            ~Input() = default;
            nts::Tristate compute(std::size_t pin) final {(void) pin; return this->state;};
            void simulate(std::size_t tick) final {(void) tick;};
            void updateState(nts::Tristate newState) {this->state = newState;}
        };
}

#endif /* INPUT_HPP_ */
