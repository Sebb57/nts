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
#include <memory>
#include <string>
#include <unordered_map>

namespace nts {
    class NanoTekSpice {
        std::unordered_map<std::string, std::unique_ptr<IComponent>> components;

        public:
            void addComponent(std::string componentName, IComponent*& component);
            bool containsComponent(std::string name);
    };

    int ntsBegin(std::string filePath);
}


#endif /* NANO_TEK_SPICE_HPP_ */
