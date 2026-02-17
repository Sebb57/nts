/*
** EPITECH PROJECT, 2026
** nts
** File description:
** 2716.hpp
*/

#ifndef _2716_HPP_
    #define _2716_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define _2716_N_PINS 24
    #define _2716_VSS 12
    #define _2716_VDD 24
    #define _2716_VPP 21

    #define _2716_INPUTA0 8
    #define _2716_INPUTA1 7
    #define _2716_INPUTA2 6
    #define _2716_INPUTA3 5
    #define _2716_INPUTA4 4
    #define _2716_INPUTA5 3
    #define _2716_INPUTA6 2
    #define _2716_INPUTA7 1
    #define _2716_INPUTA8 23
    #define _2716_INPUTA9 22
    #define _2716_INPUTA10 19

    #define _2716_INPUTCEB 18
    #define _2716_INPUTOEB 20

    #define _2716_OUTPUTO0 9
    #define _2716_OUTPUTO1 10
    #define _2716_OUTPUTO2 11
    #define _2716_OUTPUTO3 13
    #define _2716_OUTPUTO4 14
    #define _2716_OUTPUTO5 15
    #define _2716_OUTPUTO6 16
    #define _2716_OUTPUTO7 17

namespace nts {
    class Rom : public nts::AComponent {
        char memory[2048] = "\0";

        public:
            Rom();
            ~Rom() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}

            class RomFileNotFoundException : public std::exception {
                public:
                    const char* what() const noexcept { return "File rom.bin not found"; }
            };
    };
}

#endif /* _2716_HPP_ */
