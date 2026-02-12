/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** NanoTekSpice
*/

#include "NanoTekSpice.hpp"
#include "Parser.hpp"
#include "Shell.hpp"
#include <memory>
#include <unordered_map>
#include <utility>

void nts::NanoTekSpice::addComponent(const std::string& componentName, nts::IComponent*& component)
{
    if (!this->containsComponent(componentName))
        throw nts::NanoTekSpice::UndefinedComponentException(componentName);

    std::unique_ptr<nts::IComponent> tmp(component);
    this->_components[componentName] = std::move(tmp);
}

bool nts::NanoTekSpice::containsComponent(const std::string& name)
{
    return this->_components.find(name) != this->_components.end();
}

nts::IComponent* nts::NanoTekSpice::getComponent(const std::string& name)
{
    if (!this->containsComponent(name))
        throw nts::NanoTekSpice::UndefinedComponentException(name);

    return this->_components[name].get();
}

int nts::ntsBegin(std::string filePath)
{
    NanoTekSpice nano;

    nts::Parser::parseConfigFile(filePath, nano);
    nts::Shell shell = nts::Shell(nano);
    return shell.MainShellLoop();
}
