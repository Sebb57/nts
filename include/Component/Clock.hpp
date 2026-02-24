/*
** EPITECH PROJECT, 2026
** nts
** File description:
** Clock.hpp
*/

#ifndef CLOCK_HPP_
    #define CLOCK_HPP_

#include "AComponent.hpp"
#include "IComponent.hpp"
#include "Input.hpp"

    #define CLOCK_N_PINS 1

namespace nts{
    class Clock : public Input {
        protected:
            bool hasChanged = false;

        public:
            Clock();
            nts::Tristate compute(std::size_t pin) final;
            void setState(nts::Tristate newState) override;
            void simulate(std::size_t tick) final;
    };
    std::ostream& operator<<(std::ostream& s, Clock& i);
}

#endif /* CLOCK_HPP_ */
