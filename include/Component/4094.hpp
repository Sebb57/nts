/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4094.hpp
*/

#ifndef _4094_HPP_
    #define _4094_HPP_

#include "AComponent.hpp"
#include <cstdint>

    #define _4094_N_PINS 16
    #define _4094_VSS 8
    #define _4094_VDD 16

    #define _4094_STROBE 1
    #define _4094_DATA 2
    #define _4094_CLOCK 3
    #define _4094_OUTPUT_ENABLE 15

    #define _4094_Q1 4
    #define _4094_Q2 5
    #define _4094_Q3 6
    #define _4094_Q4 7
    #define _4094_Q5 14
    #define _4094_Q6 13
    #define _4094_Q7 12
    #define _4094_Q8 11
    #define _4094_QS  9
    #define _4094_QPS 10

namespace nts {
    class ShiftRegister : public nts::AComponent {
        uint8_t _shiftReg = 0;
        uint8_t _storageReg = 0;
        uint8_t _prevShiftReg = 0; 
        nts::Tristate _prevClock = nts::Tristate::Undefined;
        public:
            ShiftRegister();
            virtual ~ShiftRegister() = default;
            nts::Tristate compute(std::size_t pin) override;
            void simulate(std::size_t tick) override;

    };
}

#endif /* _4094_HPP_ */
