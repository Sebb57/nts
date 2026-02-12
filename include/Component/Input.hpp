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

    #define INPUT_N_PINS 1

namespace nts {
    class Input : public nts::AComponent {
        nts::Tristate state = nts::Undefined;
        public:
            Input();
            ~Input() = default;
            nts::Tristate compute(std::size_t pin) override;
            void setState(nts::Tristate newState) {this->state = newState;}
            void simulate() override {}
            void updateState() final {}
            // void print() {if (state == nts::True) std::cout << "true" << std::endl; else std::cout << "false/u" << std::endl;}
        };
}

#endif /* INPUT_HPP_ */
