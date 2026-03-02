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
#include "And.hpp"
#include "Input.hpp"
#include "False.hpp"
#include "Logger.hpp"
#include "Nand.hpp"
#include "Nor.hpp"
#include "Not.hpp"
#include "Or.hpp"
#include "Output.hpp"
#include "True.hpp"
#include "Xor.hpp"
#include "2716.hpp"
#include "4001.hpp"
#include "4008.hpp"
#include "4011.hpp"
#include "4013.hpp"
#include "4017.hpp"
#include "4030.hpp"
#include "4040.hpp"
#include "4069.hpp"
#include "4071.hpp"
#include "4081.hpp"
#include "4512.hpp"
#include "4514.hpp"
#include "4801.hpp"
#include "4094.hpp"

namespace nts {
    template<typename T>
    static std::unique_ptr<IComponent> create() {return std::make_unique<T>();}

    class ComponentFactory {
        static std::unordered_map<std::string, std::function<std::unique_ptr<IComponent>()>> ctorList;
        
        public:
            static std::unique_ptr<IComponent> createComponent(std::string type);

            class BadComponentTypeException : public std::exception {
                public: 
                    const char* what() const noexcept override {return "Invalid Chipset";}
            };
    };
}

#endif /* COMPONENTFACTORY_HPP_ */
