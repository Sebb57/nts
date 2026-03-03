/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Parser
*/

#include "ComponentFactory.hpp"
#include "NanoTekSpice.hpp"
#include "Parser.hpp"
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <vector>

static std::string ignoreComment(const std::string &line)
{
    size_t pos = line.find(COMMENT_CHARACTER);
    if (pos != std::string::npos)
        return line.substr(0, pos);
    return line;
}

static std::vector<std::string> parseLine(const std::string &line)
{
    std::vector<std::string> words;
    std::istringstream iss(line);
    std::string word;

    while (iss >> word)
        words.push_back(word);
    return words;
}

void nts::Parser::getLinks(std::ifstream& file, NanoTekSpice& nano)
{
    (void) nano;
    std::vector<std::string> words;
    std::string line;

    while (std::getline(file, line)) {
        line = ignoreComment(line);
        if (line.empty())
            continue;

        words = parseLine(line);
        if (words.empty())
            continue;
        if (words.size() != 2)
            throw BadArgumentNumber();

        std::regex reg("^(.+):([0-9]+)");
        std::smatch match1;
        std::smatch match2;

        if (!std::regex_search(words[0], match1, reg) || !std::regex_search(words[1], match2, reg))
            throw BadLinkSyntexException();

        if (!nano.containsComponent(match1[1].str()))
            throw nts::UndefinedComponentException();
        if (!nano.containsComponent(match2[1].str()))
            throw nts::UndefinedComponentException();

        nts::IComponent* component1 = nano.getComponent(match1[1].str());
        nts::IComponent* component2 = nano.getComponent(match2[1].str());
        int pin1 = std::stoi(match1[2].str());
        int pin2 = std::stoi(match2[2].str());

        component1->setLink(pin1, *component2, pin2);
        component2->setLink(pin2, *component1, pin1);
    }
}

void nts::Parser::getChipsets(std::ifstream& file, NanoTekSpice& nano)
{
    (void) nano;
    std::vector<std::string> words;
    std::string line;

    while (std::getline(file, line)) {
        line = ignoreComment(line);
        if (line.empty())
            continue;
        words = parseLine(line);
        if (words.empty())
            continue;
        if (words[0] == LINKS_STATEMENT)
            return;

        if (words.size() != 2) {
            std::cout<<line<<std::endl;
            throw BadArgumentNumber();
        }

        try
        {
            std::unique_ptr<nts::IComponent> tmpComponent = nts::ComponentFactory::createComponent(words[0]);

            if (nano.containsComponent(words[1]))
                throw nts::AlreadySetComponent();
            if (words[0] == "input" || words[0] == "clock")
                nano.addInput(words[1], tmpComponent.get());
            if (words[0] == "output" || words[0] == "logger")
                nano.addOutput(words[1], tmpComponent.get());
            nano.addComponent(words[1], std::move(tmpComponent));
        }
        catch (nts::ComponentFactory::BadComponentTypeException& e)
        {
            throw nts::Parser::BadComponentTypeException(e.what());
        }
    }
    throw NoLinksStatementException();
}

void nts::Parser::parseConfigFile(std::string filePath, NanoTekSpice& nano)
{
    if (filePath.substr(filePath.find_last_of(".") + 1) != "nts")
        throw nts::Parser::WrongExtensionException();

    std::ifstream file;
    std::string line;
    std::vector<std::string> words;

    file.open(filePath);
    while (std::getline(file, line)) {
        line = ignoreComment(line);
        if (line.empty())
            continue;
        words = parseLine(line);
        if (words.empty())
            continue;
        if (words[0] == CHIPSETS_STATEMENT)
            break;
        else
            throw NoChipsetsStatementException();
    }
    nts::Parser::getChipsets(file, nano);

    if (nano.empty())
        throw nts::Parser::ZeroComponentException();

    nts::Parser::getLinks(file, nano);
    file.close();
}
