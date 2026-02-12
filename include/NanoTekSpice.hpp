/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** NanoTekSpice
*/

#ifndef NANO_TEK_SPICE_HPP_
    #define NANO_TEK_SPICE_HPP_

    #define SUCCESS 0
    #define FAILURE 84

#include "IComponent.hpp"
#include <exception>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace nts {
    class NanoTekSpice {

        public:
            std::unordered_map<std::string, std::unique_ptr<IComponent>> _components;
            void addComponent(const std::string& componentName, std::unique_ptr<IComponent> component);
            bool containsComponent(const std::string& name);
            bool empty() { return this->_components.empty(); }
            IComponent* getComponent(const std::string& name);

            class UndefinedComponentException : public std::exception {
                public:
                    const char* what() const noexcept { return "Link to undefined component"; }
            };
    };

    class MultipleValuesToInputException : public std::exception {
        public:
            const char* what() const noexcept { return "Input has received multiple values"; }
    };

    int ntsBegin(std::string filePath);
    Tristate getInputValue(std::vector<Link> pinLinks);
}


#endif /* NANO_TEK_SPICE_HPP_ */
