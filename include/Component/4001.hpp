/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 4001.hpp
*/

#ifndef _4001_HPP_
    #define _4001_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include "Nor.hpp"
#include <memory>
#include <vector>

    #define _4001_N_PINS 14
    #define _4001_N_NOR 4
    #define _4001_VSS 7

    #define _4001_INPUT1_1 1
    #define _4001_INPUT1_2 2
    #define _4001_OUTPUT1 3

    #define _4001_INPUT2_1 5
    #define _4001_INPUT2_2 6
    #define _4001_OUTPUT2 4

    #define _4001_INPUT3_1 8
    #define _4001_INPUT3_2 9
    #define _4001_OUTPUT3 10

    #define _4001_INPUT4_1 12
    #define _4001_INPUT4_2 13
    #define _4001_OUTPUT4 11

namespace nts {
    class FourNor : public nts::AComponent {
        std::vector<std::unique_ptr<nts::Nor>> norArray;
    public:    
        FourNor();
        ~FourNor() = default;
        nts::Tristate compute(std::size_t pin) final;
        void simulate() final {}
        void updateState() final {}
    };
}

#endif /* _4001_HPP_ */
