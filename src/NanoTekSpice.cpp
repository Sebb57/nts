/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** NanoTekSpice
*/

#include "NanoTekSpice.hpp"
#include "Output.hpp"
#include "Parser.hpp"
#include "Shell.hpp"
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

void nts::NanoTekSpice::addComponent(const std::string& componentName, std::unique_ptr<nts::IComponent> component)
{
    if (this->containsComponent(componentName))
        throw nts::AlreadySetComponent();

    this->_components[componentName] = std::move(component);
}

void nts::NanoTekSpice::addInput(const std::string& componentName, nts::IComponent* component)
{
    this->_inputs[componentName] = component;
}

void nts::NanoTekSpice::addOutput(const std::string& componentName, nts::IComponent* component)
{
    this->_outputs[componentName] = component;
}

bool nts::NanoTekSpice::containsComponent(const std::string& name)
{
    return this->_components.find(name) != this->_components.end();
}

nts::IComponent* nts::NanoTekSpice::getComponent(const std::string& name)
{
    if (!this->containsComponent(name))
        throw nts::UndefinedComponentException();

    return this->_components[name].get();
}

nts::Tristate nts::getInputValue(std::vector<Link> pinLinks, const IComponent* component)
{
    nts::Tristate value = nts::Tristate::Undefined;
    nts::Tristate tmp = nts::Tristate::Undefined;

    for (nts::Link link: pinLinks) {
        if (&link.component == component)
        throw InfiniteLoopException();
        if (dynamic_cast<nts::Output*>(&link.component))
            continue;
        tmp = link.component.compute(link.pin);
        if (tmp != nts::Tristate::Undefined && value != nts::Tristate::Undefined)
            throw MultipleValuesToInputException();
        value = tmp;
    }
    return value;
}

int nts::ntsBegin(std::string filePath)
{
    NanoTekSpice nano;

    try
    {
        nts::Parser::parseConfigFile(filePath, nano);
    }
    catch (nts::Parser::ParserException& e)
    {
        std::cerr << "Parser error: " << e.what() << std::endl;
        return FAILURE;
    }
    catch (nts::NanoTekSpiceException& e)
    {
        std::cerr << "Parser error: " << e.what() << std::endl;
        return FAILURE;
    }

    nts::Shell shell = nts::Shell(nano);
    try
    {
        return shell.MainShellLoop();
    }
    catch (nts::InfiniteLoopException& e)
    {
        std::cerr << std::endl << e.what() << std::endl;
        return FAILURE;
    }
}
