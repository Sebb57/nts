/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Input.hpp
*/

#ifndef INPUT_HPP_
    #define INPUT_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"

    #define INPUT_N_PINS 1

namespace nts {
    class Input : public AComponent {
        protected:
            nts::Tristate _state = nts::Undefined;
            nts::Tristate _nextState = nts::Undefined;

        public:
            Input();
            ~Input() = default;
            nts::Tristate compute(std::size_t pin) override;
            void setState(nts::Tristate newState) {this->_nextState = newState;}
            void simulate() override {}
            void updateState() final {this->_state = this->_nextState;}
    };
    std::ostream& operator<<(std::ostream& s, Input& i);
}

#endif /* INPUT_HPP_ */
