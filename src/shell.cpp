/*
** EPITECH PROJECT, 2026
** nts
** File description:
** shell.cpp
*/

#include "Shell.hpp"
#include <string>
#include <csignal>
#include <sstream>
 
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
        if (this->shellCommands[this->line])
            (this->*shellCommands[this->line])();
        else 
            ShellSetValue();
    }
    return SUCCESS;
}

void nts::Shell::ShellExit()
{
    this->exit = true;
}

void nts::Shell::ShellDisplay() 
{
    for (auto it = this->_Circuit._components.begin(); it != this->_Circuit._components.end(); ++it) {
        std::cout << it->first << std::endl;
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
    std::cout << "set value" << std::endl;
}
