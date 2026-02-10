/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** Parser
*/

#ifndef PARSER_HPP_
    #define PARSER_HPP_

#include <string>

    #define COMMENT_CHARACTER "#"

namespace nts {
    class Parser {
        // static void getChipsets();
        // static void getLinks();

        public:
            static void parseConfigFile(std::string filePath);

            enum ParseStep {
                NOTHING,
                CHIPSETS,
                LINKS
            };
    };
}

#endif /* PARSER_HPP_ */
