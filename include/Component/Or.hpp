/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Or.hpp
*/

#ifndef OR_HPP_
    #define OR_HPP_

#include "AComponent.hpp"

    #define OR_N_PINS 3
    #define OR_INPUT1 1
    #define OR_INPUT2 2
    #define OR_OUTPUT 3

namespace nts {
    class Or : public nts::AComponent {
        public:
            Or();
            ~Or() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}

            static Tristate OrOperation(Tristate value1, Tristate value2);
    };
};

#endif /* OR_HPP_ */
