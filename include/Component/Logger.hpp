/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Logger.hpp
*/

#ifndef LOGGER_HPP_
    #define LOGGER_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include <memory>
#include <vector>

    #define LOGGER_N_PINS 10

    #define LOGGER_INPUTI1 1
    #define LOGGER_INPUTI2 2
    #define LOGGER_INPUTI4 3
    #define LOGGER_INPUTI8 4
    #define LOGGER_INPUTI16 5
    #define LOGGER_INPUTI32 6
    #define LOGGER_INPUTI64 7
    #define LOGGER_INPUTI128 8

    #define LOGGER_INPUTCL 9
    #define LOGGER_INPUT_INHIBIT 10

namespace nts {
    class Logger : public nts::AComponent {
        Tristate _prevClock = Tristate::Undefined;

        public:
            Logger();
            ~Logger() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final;
            void updateState() final {}

            class CantOpenLoggerFileException : public std::exception {
                public:
                    const char* what() const noexcept { return "File log.bin can't be opened"; }
            };
    };
}

#endif /* LOGGER_HPP_ */
