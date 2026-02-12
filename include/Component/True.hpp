/*
** EPITECH PROJECT, 2026
** nts
** File description:
** True.hpp
*/

#ifndef TRUE_HPP_
    #define TRUE_HPP_

#include "AComponent.hpp"
#include <exception>

namespace nts {
class TrueComponent : public nts::AComponent {
        public:
            TrueComponent() = default;
            ~TrueComponent() = default;
            nts::Tristate compute(std::size_t pin) final {(void) pin; return nts::True;};
            void simulate(std::size_t tick) final {(void) tick;};
            void updateState(nts::Tristate newState) {(void) newState; throw nts::TrueComponent::IncorrectAssignTrue();}

            class IncorrectAssignTrue : public std::exception {
                const char* what() const noexcept override {return "can't set True to another state";}
            };
        };
}

#endif /* TRUE_HPP_ */
