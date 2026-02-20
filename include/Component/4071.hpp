/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4071.hpp
*/

#ifndef _4071_HPP_
    #define _4071_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4071_N_PINS 14
    #define _4071_N_OR 4
    #define _4071_VSS 7
    #define _4071_VDD 14

    #define _4071_INPUT1_1 1
    #define _4071_INPUT1_2 2
    #define _4071_OUTPUT1 3

    #define _4071_INPUT2_1 5
    #define _4071_INPUT2_2 6
    #define _4071_OUTPUT2 4

    #define _4071_INPUT3_1 8
    #define _4071_INPUT3_2 9
    #define _4071_OUTPUT3 10

    #define _4071_INPUT4_1 12
    #define _4071_INPUT4_2 13
    #define _4071_OUTPUT4 11

namespace nts {
    class FourOr : public nts::AComponent {
        std::vector<std::unique_ptr<IComponent>> _ors;

        public:
            FourOr();
            ~FourOr() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final;
    };
}

#endif /* _4071_HPP_ */
