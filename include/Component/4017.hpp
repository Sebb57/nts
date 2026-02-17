/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4017.hpp
*/

#ifndef _4017_HPP_
    #define _4017_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"

    #define _4017_N_PINS 16
    #define _4017_VSS 8
    #define _4017_VDD 16

    #define _4017_OUTPUT0 3
    #define _4017_OUTPUT1 2
    #define _4017_OUTPUT2 4
    #define _4017_OUTPUT3 7
    #define _4017_OUTPUT4 10
    #define _4017_OUTPUT5 1
    #define _4017_OUTPUT6 5
    #define _4017_OUTPUT7 6
    #define _4017_OUTPUT8 9
    #define _4017_OUTPUT9 11

    #define _4017_CLOCK_ENABLED 13
    #define _4017_CLOCK 14
    #define _4017_RESET 15

namespace nts {
    class Johnson : public nts::AComponent {
        nts::Tristate Q0 = nts::Tristate::Undefined;
        nts::Tristate Q1 = nts::Tristate::Undefined;
        nts::Tristate Q2 = nts::Tristate::Undefined;
        nts::Tristate Q3 = nts::Tristate::Undefined;
        nts::Tristate Q4 = nts::Tristate::Undefined;
        nts::Tristate Q5 = nts::Tristate::Undefined;
        nts::Tristate Q6 = nts::Tristate::Undefined;
        nts::Tristate Q7 = nts::Tristate::Undefined;
        nts::Tristate Q8 = nts::Tristate::Undefined;
        nts::Tristate Q9 = nts::Tristate::Undefined;
        nts::Tristate MR = nts::Tristate::Undefined;
        nts::Tristate clockEnabled = nts::Tristate::Undefined;

        nts::Tristate pins[10] = {this->Q0, this->Q1, this->Q2, this->Q3, this->Q4, this->Q5, this->Q6, this->Q7, this->Q8, this->Q9};

        public:
            Johnson();
            ~Johnson() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final;
            void updateState() final {}
    };
}

#endif /* 4017_HPP_ */

