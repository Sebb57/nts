/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Output.hpp
*/

#ifndef OUTPUT_HPP_
    #define OUTPUT_HPP_

#include "AComponent.hpp"

    #define OUTPUT_N_PINS 1
    #define OUTPUT_INPUT 1

namespace nts {
    class Output : public nts::AComponent {
        nts::Tristate state = nts::Undefined;
        public:
            Output();
            ~Output() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate() final {}
            void updateState() final {}
    };
    std::ostream& operator<<(std::ostream& s, Output& i);
}

#endif /* OUTPUT_HPP_ */
