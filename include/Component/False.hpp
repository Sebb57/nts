/*
** EPITECH PROJECT, 2026
** nts
** File description:
** FalseComponent.hpp
*/

#ifndef FALSE_HPP_
    #define FALSE_HPP_

#include "AComponent.hpp"

    #define FALSE_N_PINS 1

namespace nts {
    class FalseComponent : public nts::AComponent {
        public:
            FalseComponent();
            ~FalseComponent() = default;
            nts::Tristate compute(std::size_t pin) final;
            void simulate(std::size_t tick) final {(void) tick;};
            void updateState() final {}
        };
}

#endif /* FALSE_HPP_ */
