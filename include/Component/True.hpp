/*
** EPITECH PROJECT, 2026
** nts
** File description:
** True.hpp
*/

#ifndef TRUE_HPP_
    #define TRUE_HPP_

#include "AComponent.hpp"

    #define TRUE_N_PINS 1

namespace nts {
    class TrueComponent : public nts::AComponent {
        public:
            TrueComponent();
            ~TrueComponent() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final {(void) tick;};
            void updateState() final {}
        };
}

#endif /* TRUE_HPP_ */
