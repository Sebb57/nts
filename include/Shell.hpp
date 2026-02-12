/*
** EPITECH PROJECT, 2026
** nts
** File description:
** shell.hpp
*/

#ifndef SHELL_HPP_
    #define SHELL_HPP_

#include <iostream>
#include <map>
#include <functional>
#include <csignal>
#include "NanoTekSpice.hpp"

    #define ASSIGNMENT_OPERATOR "="
    
namespace nts {
    inline volatile std::sig_atomic_t gSignalStatus = 0;

    class Shell {
        NanoTekSpice& _Circuit;
        std::string line = "";
        bool exit = false;
        bool loopExit = false;

        static void ShellSignalHandler(int signal);
        void ShellExit();
        void ShellDisplay();
        void ShellSimulate();
        void ShellLoop();
        void ShellSetValue();

        std::map<std::string, void (Shell::*)()> shellCommands = {
             {"exit", &Shell::ShellExit},
             {"display", &Shell::ShellDisplay},
             {"simulate", &Shell::ShellSimulate}, 
             {"loop", &Shell::ShellLoop}
        };

        public:
            Shell(NanoTekSpice& Circuit) : _Circuit(Circuit) {}
            ~Shell() = default;

            int MainShellLoop();
    };
}

#endif /* SHELL_HPP_ */
