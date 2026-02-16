/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** main
*/

#include "NanoTekSpice.hpp"
#include <iostream>

static bool help(std::string arg)
{
    if (arg != "-h" && arg != "--help")
        return false;
    std::cout << "Usage:" << std::endl;
    std::cout << "\t./nanotekspice <configuration_file>" << std::endl;
    return true;
}

int main(const int ac, const char * const av[])
{
    if (ac == 1) {
        std::cerr << "Error: a configuration file is needed" << std::endl;
        return FAILURE;
    }
    if (ac > 2) {
        std::cerr << "Error: only one configuration file is needed" << std::endl;
        return FAILURE;
    }
    if (help(av[1]))
        return SUCCESS;
    try
    {
        return nts::ntsBegin(av[1]);
    }
    catch (...)
    {
        std::cerr << "An unknown error has occured" << std::endl;
    }
}
