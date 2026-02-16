/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4514.hpp
*/

#ifndef _4514_HPP_
    #define _4514_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4514_N_PINS 24
    #define _4514_VSS 12
    #define _4514_VDD 24

    #define _4514_INPUTA 2
    #define _4514_INPUTB 3
    #define _4514_INPUTC 21
    #define _4514_INPUTD 22

    #define _4514_INPUT_STROBE 1
    #define _4514_INPUT_INHIBIT 23

    #define _4514_OUTPUTS0 11
    #define _4514_OUTPUTS1 10
    #define _4514_OUTPUTS2 9
    #define _4514_OUTPUTS3 8
    #define _4514_OUTPUTS4 7
    #define _4514_OUTPUTS5 6
    #define _4514_OUTPUTS6 5
    #define _4514_OUTPUTS7 4
    #define _4514_OUTPUTS8 18
    #define _4514_OUTPUTS9 17
    #define _4514_OUTPUTS10 20
    #define _4514_OUTPUTS11 19
    #define _4514_OUTPUTS12 14
    #define _4514_OUTPUTS13 13
    #define _4514_OUTPUTS14 16
    #define _4514_OUTPUTS15 15

namespace nts {
    class Decoder : public nts::AComponent {
        unsigned int prevN = 0;

        public:
            Decoder();
            ~Decoder() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}
    };
}

#endif /* _4514_HPP_ */
