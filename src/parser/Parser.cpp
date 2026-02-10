/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Parser
*/

#include "Parser.hpp"
#include <fstream>
#include <iostream>

static std::string ignoreComment(const std::string &line)
{
    size_t pos = line.find(COMMENT_CHARACTER);
    if (pos != std::string::npos)
        return line.substr(0, pos);
    return line;
}

void nts::Parser::parseConfigFile(std::string filePath)
{
    std::ifstream file;
    std::string line;
    nts::Parser::ParseStep parseStep = nts::Parser::ParseStep::NOTHING;

    file.open(filePath);
    while (std::getline(file, line)) {
        line = ignoreComment(line);
        if (line.empty())
            continue;
        
        switch (parseStep) {
            case nts::Parser::ParseStep::NOTHING:
                if (line == ".chipsets:")
                    parseStep = nts::Parser::ParseStep::CHIPSETS;
                break;
            case nts::Parser::ParseStep::CHIPSETS:
                break;
            case nts::Parser::ParseStep::LINKS:
                break;
        }
    }
    file.close();
}
