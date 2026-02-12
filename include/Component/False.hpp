/*
** EPITECH PROJECT, 2026
** nts
** File description:
** FalseComponent.hpp
*/

#ifndef FALSE_HPP_
    #define FALSE_HPP_

#include "AComponent.hpp"

namespace nts {
    class FalseComponent : public nts::AComponent {
        public:
            FalseComponent() = default;
            ~FalseComponent() = default;
            nts::Tristate compute(std::size_t pin) final {(void) pin; return nts::False;};
            void simulate(std::size_t tick) final {(void) tick;};
        };
}

#endif /* FALSE_HPP_ */
