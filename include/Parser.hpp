/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Parser
*/

#ifndef PARSER_HPP_
    #define PARSER_HPP_

#include "NanoTekSpice.hpp"
#include <exception>
#include <fstream>
#include <string>

    #define COMMENT_CHARACTER "#"
    #define CHIPSETS_STATEMENT ".chipsets:"
    #define LINKS_STATEMENT ".links:"

namespace nts {
    class Parser {
        static void getChipsets(std::ifstream& file, NanoTekSpice& nano);
        static void getLinks(std::ifstream& file, NanoTekSpice& nano);

        public:
            static void parseConfigFile(std::string filePath, NanoTekSpice& nano);

            class ParserException : public std::exception {
                public:
                    virtual const char* what() const noexcept = 0;
            };

            class WrongExtensionException : public ParserException {
                public:
                    const char* what() const noexcept override { return "The file extension has to be '.nts'"; }
            };

            class NoChipsetsStatementException : public ParserException {
                public:
                    const char* what() const noexcept override { return "'.chipsets:' has to be at the beginning of the configuration file"; }
            };

            class BadArgumentNumber : public ParserException {
                public:
                    const char* what() const noexcept override { return "Chipset wrongly set: <chipset_type> <chipset_name>"; }
            };

            class BadComponentTypeException : public ParserException {
                std::string _msg;

                public:
                    BadComponentTypeException() : _msg("Bad component type") {}
                    BadComponentTypeException(std::string msg) : _msg(msg) {}
                    const char* what() const noexcept override { return this->_msg.c_str(); }
            };

            class ZeroComponentException : public ParserException {
                public:
                    const char* what() const noexcept override { return "At least one component has to be created"; }
            };

            class NoLinksStatementException : public ParserException {
                public:
                    const char* what() const noexcept override { return "'.links:' has to be in the configuration file"; }
            };

            class BadLinkSyntexException : public ParserException {
                public:
                    const char* what() const noexcept override { return "Link wrongly set: <component1>:<port1> <component2>:<port2>"; }
            };
    };
}

#endif /* PARSER_HPP_ */
