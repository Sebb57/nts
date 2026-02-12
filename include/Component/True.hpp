/*
** EPITECH PROJECT, 2026
** nts
** File description:
** True.hpp
*/

#ifndef TRUE_HPP_
    #define TRUE_HPP_

#include "AComponent.hpp"

namespace nts {
class TrueComponent : public nts::AComponent {
        public:
            TrueComponent() = default;
            ~TrueComponent() = default;
            nts::Tristate compute(std::size_t pin) final {(void) pin; return nts::True;};
            void simulate(std::size_t tick) final {(void) tick;};
        };
}

#endif /* TRUE_HPP_ */
