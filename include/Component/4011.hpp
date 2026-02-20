/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4011.hpp
*/

#ifndef _4011_HPP_
    #define _4011_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4011_N_PINS 14
    #define _4011_N_NAND 4
    #define _4011_VSS 7
    #define _4011_VDD 14

    #define _4011_INPUT1_1 1
    #define _4011_INPUT1_2 2
    #define _4011_OUTPUT1 3

    #define _4011_INPUT2_1 5
    #define _4011_INPUT2_2 6
    #define _4011_OUTPUT2 4

    #define _4011_INPUT3_1 8
    #define _4011_INPUT3_2 9
    #define _4011_OUTPUT3 10

    #define _4011_INPUT4_1 12
    #define _4011_INPUT4_2 13
    #define _4011_OUTPUT4 11

namespace nts {
    class FourNand : public nts::AComponent {
        std::vector<std::unique_ptr<IComponent>> _nands;

        public:
            FourNand();
            ~FourNand() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final;
    };
}

#endif /* _4011_HPP_ */
