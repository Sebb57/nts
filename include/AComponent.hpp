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
#include <memory>
#include <unordered_map>
#include <vector>

namespace nts {
    class AComponent : public IComponent {
        std::vector<std::unordered_map<std::size_t, std::unique_ptr<Link>>> pinLinks;
        std::vector<nts::Tristate> output;
        std::size_t computedTick = 0 - 1;

        public:
            virtual void simulate(std::size_t tick);
            virtual nts::Tristate compute(std::size_t pin) = 0;
            virtual void setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin, Link::LinkType linkType) final;
            virtual std::unordered_map<std::size_t, std::unique_ptr<Link>>& getLink(std::size_t pin) final;
            virtual std::unordered_map<std::size_t, std::unique_ptr<Link>> getLink(std::size_t pin) const final;
    };

    class OutOfRangeException : public std::exception {
        public:
            const char *what() const noexcept { return "Out of range"; }
    };
}

#endif /* ACOMPONENT_HPP_ */
