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
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace nts {
    class NanoTekSpice {
        std::map<std::string, IComponent*> _inputs;
        std::map<std::string, IComponent*> _outputs;
        std::size_t tick = 0;

        public:
            std::unordered_map<std::string, std::unique_ptr<IComponent>> _components;

            void addComponent(const std::string& componentName, std::unique_ptr<IComponent> component);
            void addInput(const std::string& componentName, IComponent* component);
            void addOutput(const std::string& componentName, IComponent* component);
            bool containsComponent(const std::string& name);
            bool empty() { return this->_components.empty(); }
            IComponent* getComponent(const std::string& name);
            const std::map<std::string, IComponent*> getInputs() const { return this->_inputs; };
            const std::map<std::string, IComponent*> getOutputs() const { return this->_outputs; };
            std::size_t getTick() {return this->tick;}
            void incrTick() {this->tick += 1;}

        };

    class NanoTekSpiceException : public std::exception {
        public:
            virtual const char* what() const noexcept = 0;
    };

    class AlreadySetComponent : public NanoTekSpiceException {
        public:
            const char* what() const noexcept final { return "Components can't have the same name"; }
    };

    class UndefinedComponentException : public NanoTekSpiceException {
        public:
            const char* what() const noexcept final { return "Link to undefined component"; }
    };

    class MultipleValuesToInputException : public NanoTekSpiceException {
        public:
            const char* what() const noexcept final { return "Input has received multiple values"; }
    };

    class InfiniteLoopException : public NanoTekSpiceException {
        public:
            const char* what() const noexcept final { return "An infinite loop has been observed"; }
    };

    class OutOfRangeException : public NanoTekSpiceException {
        public:
            const char* what() const noexcept final { return "Out of range"; }
    };

    int ntsBegin(std::string filePath);
    Tristate getInputValue(std::vector<Link> pinLinks, const IComponent* component);
}


#endif /* NANO_TEK_SPICE_HPP_ */
