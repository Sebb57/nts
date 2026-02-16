/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Not.hpp
*/

#ifndef NOT_HPP_
    #define NOT_HPP_

#include "AComponent.hpp"

    #define NOT_N_PINS 2
    #define NOT_INPUT 1
    #define NOT_OUTPUT 2

namespace nts {
    class Not : public nts::AComponent {
        public:
            Not();
            ~Not() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}

            static Tristate NotOperation(Tristate value);
    };
}

#endif /* NOT_HPP_ */
