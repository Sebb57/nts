/*
** EPITECH PROJECT, 2026
** nts
** File description:
** ComponentFactory.hpp
*/

#ifndef COMPONENTFACTORY_HPP_
    #define COMPONENTFACTORY_HPP_

#include <exception>
#include <functional>
#include <memory>
#include <unordered_map>
#include "Clock.hpp"
#include "IComponent.hpp"
#include "Not.hpp"
#include "Input.hpp"
#include "True.hpp"
#include "False.hpp"

namespace nts {
    template<typename T>
    static std::unique_ptr<IComponent> create() {return std::make_unique<T>();}

    class ComponentFactory {
        std::unordered_map<std::string, std::function<std::unique_ptr<IComponent>()>> ctorList = {
            {"input", create<nts::Input>},
            {"true", create<nts::TrueComponent>},
            {"false", create<nts::FalseComponent>},
            {"clock", create<nts::Clock>},
            {"not", create<nts::Not>}
        };

        public:
            std::unique_ptr<IComponent> CreateComponent(std::string type);

            class BadComponentTypeException : public std::exception {
                public: 
                    const char* what() const noexcept override {return "Invalid Chipset";}
            };
    };
}

#endif /* COMPONENTFACTORY_HPP_ */
