/*
** EPITECH PROJECT, 2026
** nts
** File description:
** AComponent.hpp
*/

#ifndef ACOMPONENT_HPP_
    #define ACOMPONENT_HPP_

#include "IComponent.hpp"
#include <exception>
#include <vector>

namespace nts {
    class AComponent : public IComponent {
        protected:
            std::vector<std::vector<Link>> pinLinks;
            std::vector<nts::Tristate> output;

        public:
            virtual ~AComponent() = default;
            virtual void setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin) final;
    };

    class OutOfRangeException : public std::exception {
        public:
            const char *what() const noexcept { return "Out of range"; }
    };
}

#endif /* ACOMPONENT_HPP_ */
