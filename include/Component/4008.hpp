/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4008.hpp
*/

#ifndef _4008_HPP_
    #define _4008_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4008_N_PINS 16
    #define _4008_N_NOR 4
    #define _4008_VSS 8
    #define _4008_VDD 16

    #define _4008_INPUTA1 7
    #define _4008_INPUTA2 5
    #define _4008_INPUTA3 3
    #define _4008_INPUTA4 1
    
    #define _4008_INPUTB1 6
    #define _4008_INPUTB2 4
    #define _4008_INPUTB3 2
    #define _4008_INPUTB4 15

    #define _4008_INPUTC1 9

    #define _4008_OUTPUTS1 10
    #define _4008_OUTPUTS2 11
    #define _4008_OUTPUTS3 12
    #define _4008_OUTPUTS4 13
    #define _4008_OUTPUTCO 14

namespace nts {
    class Adder : public nts::AComponent {
        public:
            struct AddStruct {
                nts::Tristate res;
                nts::Tristate carry;
            };

            Adder();
            ~Adder() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}
    };
}

#endif /* _4008_HPP_ */
