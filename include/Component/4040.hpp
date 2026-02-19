/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4040.hpp
*/

#ifndef _4040_HPP_
    #define _4040_HPP_

#include "AComponent.hpp"

    #define _4040_N_PINS 16
    #define _4040_VSS 8
    #define _4040_VDD 16

    #define _4040_OUTPUT0  9
    #define _4040_OUTPUT1  7
    #define _4040_OUTPUT2  6
    #define _4040_OUTPUT3  5
    #define _4040_OUTPUT4  3
    #define _4040_OUTPUT5  2
    #define _4040_OUTPUT6  4
    #define _4040_OUTPUT7  13
    #define _4040_OUTPUT8  12
    #define _4040_OUTPUT9  14
    #define _4040_OUTPUT10 15
    #define _4040_OUTPUT11 1

    #define _4040_CLOCK    10
    #define _4040_RESET    11

namespace nts {
    class Counter : public nts::AComponent {
        int _counterState = 0;
        nts::Tristate _prevClock = nts::Tristate::Undefined;

        public:
            Counter();
            ~Counter() = default;
            nts::Tristate compute(std::size_t pin) override;
            void simulate(std::size_t tick) override;

    };
}

#endif /* _4040_HPP_ */
