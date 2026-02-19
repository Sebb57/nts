/*
** EPITECH PROJECT, 2026
** nts
** File description:
** AComponent.hpp
*/

#ifndef ACOMPONENT_HPP_
    #define ACOMPONENT_HPP_

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include <exception>
#include <vector>

namespace nts {
    class AComponent : public IComponent {
        protected:
            std::vector<std::vector<Link>> pinLinks;
            std::size_t lastComputedTick = 0;
            bool _isProcessing = false;

        public:
            virtual ~AComponent() = default;
            virtual void setLink(std::size_t pin, nts::IComponent& other, std::size_t otherPin) final;
    };
}

#endif /* ACOMPONENT_HPP_ */
