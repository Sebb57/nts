/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4081.hpp
*/

#ifndef _4081_HPP_
    #define _4081_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4081_N_PINS 14
    #define _4081_N_AND 4
    #define _4081_VSS 7
    #define _4081_VDD 14

    #define _4081_INPUT1_1 1
    #define _4081_INPUT1_2 2
    #define _4081_OUTPUT1 3

    #define _4081_INPUT2_1 5
    #define _4081_INPUT2_2 6
    #define _4081_OUTPUT2 4

    #define _4081_INPUT3_1 8
    #define _4081_INPUT3_2 9
    #define _4081_OUTPUT3 10

    #define _4081_INPUT4_1 12
    #define _4081_INPUT4_2 13
    #define _4081_OUTPUT4 11

namespace nts {
    class FourAnd : public nts::AComponent {
        std::vector<std::unique_ptr<IComponent>> _ands;

        public:
            FourAnd();
            ~FourAnd() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final;
    };
}

#endif /* _4081_HPP_ */
