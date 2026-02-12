/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Not.hpp
*/

#ifndef NOT_HPP_
    #define NOT_HPP_

#include "AComponent.hpp"

namespace nts {
    class Not : public nts::AComponent {
        public:
            Not() = default;
            ~Not() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final {(void) tick;};
    };
}

#endif /* NOT_HPP_ */
