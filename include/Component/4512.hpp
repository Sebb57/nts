/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** 4512.hpp
*/

#ifndef _4512_HPP_
    #define _4512_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4512_N_PINS 16
    #define _4512_VSS 8
    #define _4512_VDD 16

    #define _4512_INPUTX0 1
    #define _4512_INPUTX1 2
    #define _4512_INPUTX2 3
    #define _4512_INPUTX3 4
    #define _4512_INPUTX4 5
    #define _4512_INPUTX5 6
    #define _4512_INPUTX6 7
    #define _4512_INPUTX7 9

    #define _4512_INPUTA 11
    #define _4512_INPUTB 12
    #define _4512_INPUTC 13

    #define _4512_INPUT_INHIBIT 10
    #define _4512_INPUTOEB 15

    #define _4512_OUTPUTZ 14

namespace nts {
    class Selector : public nts::AComponent {
        public:
            Selector();
            ~Selector() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}
    };
}

#endif /* _4512_HPP_ */
