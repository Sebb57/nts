/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4013.hpp
*/

#ifndef _4013_HPP_
    #define _4013_HPP_

#include "AComponent.hpp"
#include "Clock.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4013_N_PINS 14
    #define _4013_VSS 7
    #define _4013_VDD 14

    #define _4013_Q1 1
    #define _4013_QB1 2
    #define _4013_CLOCK1 3
    #define _4013_RESET1 4
    #define _4013_DATA1 5
    #define _4013_SET1 6

    #define _4013_Q2 13
    #define _4013_QB2 12
    #define _4013_CLOCK2 11
    #define _4013_RESET2 10
    #define _4013_DATA2 9
    #define _4013_SET2 8

namespace nts {
    class FlipFlop : public AComponent {
        Tristate Q1 = Tristate::Undefined;
        Tristate QB1 = Tristate::Undefined;
        Tristate _prevClock1 = Tristate::Undefined;

        Tristate Q2 = Tristate::Undefined;
        Tristate QB2 = Tristate::Undefined;
        Tristate _prevClock2 = Tristate::Undefined;

        public:
            FlipFlop();
            ~FlipFlop() = default;
            Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final;
            void setData(Tristate&, Tristate&, Tristate, Tristate, Tristate, Tristate, Tristate);
    };
}

#endif /* _4013_HPP_ */
