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
            void updateState(nts::Tristate newState) {(void) newState; throw nts::FalseComponent::IncorrectAssignFalse();}

            class IncorrectAssignFalse : public std::exception {
                const char* what() const noexcept override {return "can't set False to another state";}
            };
        };
}

#endif /* FALSE_HPP_ */
