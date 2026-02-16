/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Nor.hpp
*/

#ifndef NOR_HPP_
    #define NOR_HPP_

#include "AComponent.hpp"

    #define NOR_N_PINS 3
    #define NOR_INPUT1 1
    #define NOR_INPUT2 2
    #define NOR_OUTPUT 3

namespace nts {
    class Nor : public nts::AComponent {
        public:
            Nor();
            ~Nor() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}

            static Tristate NorOperation(Tristate value1, Tristate value2);
    };
};

#endif /* NOR_HPP_ */
