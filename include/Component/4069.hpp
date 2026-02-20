/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4069.hpp
*/

#ifndef _4069_HPP_
    #define _4069_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4069_N_PINS 14
    #define _4069_N_NOT 6
    #define _4069_VSS 7
    #define _4069_VDD 14

    #define _4069_INPUT1 1
    #define _4069_OUTPUT1 2

    #define _4069_INPUT2 3
    #define _4069_OUTPUT2 4

    #define _4069_INPUT3 5
    #define _4069_OUTPUT3 6

    #define _4069_INPUT4 9
    #define _4069_OUTPUT4 8

    #define _4069_INPUT5 11
    #define _4069_OUTPUT5 10

    #define _4069_INPUT6 13
    #define _4069_OUTPUT6 12

namespace nts {
    class SixNot : public nts::AComponent {
        std::vector<std::unique_ptr<IComponent>> _nots;

        public:
            SixNot();
            ~SixNot() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final;
    };
}

#endif /* _4069_HPP_ */
