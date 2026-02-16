/*
** EPITECH PROJECT, 2026
** nts
** File description:
** And.hpp
*/

#ifndef AND_HPP_
    #define AND_HPP_

#include "AComponent.hpp"

    #define AND_N_PINS 3
    #define AND_INPUT1 1
    #define AND_INPUT2 2
    #define AND_OUTPUT 3

namespace nts {
    class And : public nts::AComponent {
        public:
            And();
            ~And() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}

            static Tristate AndOperation(Tristate value1, Tristate value2);
    };
};

#endif /* AND_HPP_ */
