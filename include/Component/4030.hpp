/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4030.hpp
*/

#ifndef _4030_HPP_
    #define _4030_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4030_N_PINS 14
    #define _4030_N_XOR 4
    #define _4030_VSS 7
    #define _4030_VDD 14

    #define _4030_INPUT1_1 1
    #define _4030_INPUT1_2 2
    #define _4030_OUTPUT1 3

    #define _4030_INPUT2_1 5
    #define _4030_INPUT2_2 6
    #define _4030_OUTPUT2 4

    #define _4030_INPUT3_1 8
    #define _4030_INPUT3_2 9
    #define _4030_OUTPUT3 10

    #define _4030_INPUT4_1 12
    #define _4030_INPUT4_2 13
    #define _4030_OUTPUT4 11

namespace nts {
    class FourXor : public nts::AComponent {
        std::vector<std::unique_ptr<IComponent>> _xors;

        public:
            FourXor();
            ~FourXor() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final;
    };
}

#endif /* _4030_HPP_ */
