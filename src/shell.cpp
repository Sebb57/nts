/*
** EPITECH PROJECT, 2026
** nts
** File description:
** shell.cpp
*/

#include "IComponent.hpp"
#include "NanoTekSpice.hpp"
#include "Shell.hpp"
#include <charconv>
#include <map>
#include <memory>
#include <string>
#include <csignal>
#include <sstream>
#include "Clock.hpp"
#include "Input.hpp"
#include "Output.hpp"

void nts::Shell::ShellSignalHandler(int signal)
{
    nts::gSignalStatus = signal;
    write(STDOUT_FILENO, "\b\b  \b\b", 6);
}

int nts::Shell::MainShellLoop()
{
    std::signal(SIGINT, ShellSignalHandler);
    std::string input;
    while (this->exit == false && std::cout << "> " && std::getline(std::cin, input)) {
        std::stringstream ss(input);
        if (!(ss >> this->line))
            continue;
        if (ss >> input) {
            std::cout << "too many arguments" << std::endl;
            continue;
        }
        try
        {
            if (this->shellCommands[this->line])
                (this->*shellCommands[this->line])();
            else 
                ShellSetValue();
        }
        catch (...)
        {
            std::cerr << std::endl << nts::InfiniteLoopException().what() << std::endl;
            return FAILURE;
        }
    }
    return SUCCESS;
}

void nts::Shell::ShellExit()
{
    this->exit = true;
}

void nts::Shell::ShellDisplay() 
{
    std::map<std::string, IComponent*> inputs = this->_Circuit.getInputs();
    std::map<std::string, IComponent*> outputs = this->_Circuit.getOutputs();

    std::cout << "input(s):" << std::endl;
    for (auto it = inputs.begin(); it != inputs.end(); ++it) {
        std::cout << "\t" << it->first << ": ";
        if (auto* input = dynamic_cast<nts::Input*>(it->second)) {
            std::cout << *input << std::endl;
            continue;
        }
        if (auto* clock = dynamic_cast<nts::Clock*>(it->second))
            std::cout << *clock << std::endl;
    }

    std::cout << "output(s):" << std::endl;
    for (auto it = outputs.begin(); it != outputs.end(); ++it) {
        std::cout << "\t" << it->first << ": ";
        if (auto* output = dynamic_cast<nts::Output*>(it->second))
            std::cout << *output << std::endl;
    }
}

void nts::Shell::ShellSimulate()
{
    for (auto it = this->_Circuit._components.begin(); it != this->_Circuit._components.end(); ++it) {
        it->second->simulate();
    }
    for (auto it = this->_Circuit._components.begin(); it != this->_Circuit._components.end(); ++it) {
        it->second->updateState();
    }
}

void nts::Shell::ShellLoop()
{
    while (!this->loopExit) {
        if (nts::gSignalStatus == SIGINT) {
            this->loopExit = true;
            nts::gSignalStatus = 0;
            break;
        }
        this->ShellSimulate();
        this->ShellDisplay();
    }
    this->loopExit = false;
}


void nts::Shell::ShellSetValue()
{
    std::size_t separator = this->line.find(ASSIGNMENT_OPERATOR);
    if (separator == std::string::npos || this->line.find(ASSIGNMENT_OPERATOR, separator + 1) != std::string::npos) {
        std::cout << "incorrect input" << std::endl;
        return;
    }
    std::string name = this->line.substr(0, separator);
    std::string valueStr = this->line.substr(separator + 1);

    nts::Tristate value;
    if (valueStr == "0") {
        value = nts::False;
    } else if (valueStr == "1") {
        value = nts::True;
    } else {
        value = nts::Undefined;
    }

    std::map<std::string, IComponent*> inputs = this->_Circuit.getInputs();
    for (auto it = inputs.begin(); it != inputs.end(); ++it) {
        if (it->first == name) {
            if (auto* input = dynamic_cast<nts::Input*>(it->second)) {
                input->setState(value);
                return;
            }
            if (auto* clock = dynamic_cast<nts::Clock*>(it->second)) {
                clock->setState(value);
                return;
            }
        }
    }
    std::cout << "cannot set value" << std::endl;
}

