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
        if (this->shellCommands.contains(this->line))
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
    std::cout << "display" << std::endl;
}

void nts::Shell::ShellSimulate()
{
    std::cout << "simulate" << std::endl;
}

void nts::Shell::ShellLoop()
{
    std::cout << "loop" << std::endl;
}

void nts::Shell::ShellSetValue()
{
    std::cout << "set value" << std::endl;
}
