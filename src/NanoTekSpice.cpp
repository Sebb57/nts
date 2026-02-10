/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** NanoTekSpice
*/

#include "NanoTekSpice.hpp"
#include "Parser.hpp"

int nts::ntsBegin(std::string filePath)
{
    nts::Parser::parseConfigFile(filePath);
    return SUCCESS; // nts::Shell::shellLoop()
}
