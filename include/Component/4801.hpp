/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4801.hpp
*/

#ifndef _4801_HPP_
    #define _4801_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _4801_N_PINS 24
    #define _4801_VSS 12
    #define _4801_VDD 24

    #define _4801_INPUTA0 8
    #define _4801_INPUTA1 7
    #define _4801_INPUTA2 6
    #define _4801_INPUTA3 5
    #define _4801_INPUTA4 4
    #define _4801_INPUTA5 3
    #define _4801_INPUTA6 2
    #define _4801_INPUTA7 1
    #define _4801_INPUTA8 23
    #define _4801_INPUTA9 22

    #define _4801_INPUTCEB 18
    #define _4801_INPUTNC 19
    #define _4801_INPUTOEB 20
    #define _4801_INPUTWEB 21

    #define _4801_DQ0 9
    #define _4801_DQ1 10
    #define _4801_DQ2 11
    #define _4801_DQ3 13
    #define _4801_DQ4 14
    #define _4801_DQ5 15
    #define _4801_DQ6 16
    #define _4801_DQ7 17

namespace nts {
    class Ram : public nts::AComponent {
        char memory[1024] = "\0";

        public:
            Ram();
            ~Ram() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}
    };
}

#endif /* _4801_HPP_ */
