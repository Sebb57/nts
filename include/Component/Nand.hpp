/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Nand.hpp
*/

#ifndef NAND_HPP_
    #define NAND_HPP_

#include "AComponent.hpp"

    #define NAND_N_PINS 3
    #define NAND_INPUT1 1
    #define NAND_INPUT2 2
    #define NAND_OUTPUT 3

namespace nts {
    class Nand : public nts::AComponent {
        public:
            Nand();
            ~Nand() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}

            static Tristate NandOperation(Tristate value1, Tristate value2);
    };
};

#endif /* NAND_HPP_ */
