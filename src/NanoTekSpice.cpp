/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** NanoTekSpice
*/

#include "NanoTekSpice.hpp"
#include "Parser.hpp"
#include "Shell.hpp"

int nts::ntsBegin(std::string filePath)
{
    NanoTekSpice nano;

    nts::Parser::parseConfigFile(filePath, nano);
    nts::Shell shell = nts::Shell(nano);
    return shell.MainShellLoop();
}
