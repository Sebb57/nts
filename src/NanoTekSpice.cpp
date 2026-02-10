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
    nts::Parser::parseConfigFile(filePath);
    NanoTekSpice tmp;
    nts::Shell shell = nts::Shell(tmp);
    return shell.MainShellLoop();
}
