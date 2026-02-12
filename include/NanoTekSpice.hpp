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

namespace nts {
    class NanoTekSpice {
        std::unordered_map<std::string, std::unique_ptr<IComponent>> _components;

        public:
            void addComponent(const std::string& componentName, IComponent*& component);
            bool containsComponent(const std::string& name);
            IComponent* getComponent(const std::string& name);

            class UndefinedComponentException : public std::exception {
                std::string _name;

                public:
                    UndefinedComponentException(const std::string &name) : _name(name) {}
                    const char* what() const noexcept { return ("Link to undefined component (" + _name + ")").c_str(); }
            };
    };

    int ntsBegin(std::string filePath);
}


#endif /* NANO_TEK_SPICE_HPP_ */
