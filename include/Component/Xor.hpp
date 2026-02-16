/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Xor.hpp
*/

#ifndef XOR_HPP_
    #define XOR_HPP_

#include "AComponent.hpp"

    #define XOR_N_PINS 3
    #define XOR_INPUT1 1
    #define XOR_INPUT2 2
    #define XOR_OUTPUT 3

namespace nts {
    class Xor : public nts::AComponent {
        public:
            Xor();
            ~Xor() = default;
            Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}

            static Tristate XorOperation(Tristate value1, Tristate value2);
    };
};

#endif /* XOR_HPP_ */
