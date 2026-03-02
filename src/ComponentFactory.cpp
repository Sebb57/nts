/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** ComponentFactory.cpp
*/

#include "ComponentFactory.hpp"

std::unordered_map<std::string, std::function<std::unique_ptr<nts::IComponent>()>> nts::ComponentFactory::ctorList = {
    {"and", create<nts::And>},
    {"clock", create<nts::Clock>},
    {"false", create<nts::FalseComponent>},
    {"input", create<nts::Input>},
    {"logger", create<nts::Logger>},
    {"nand", create<nts::Nand>},
    {"nor", create<nts::Nor>},
    {"not", create<nts::Not>},
    {"or", create<nts::Or>},
    {"output", create<nts::Output>},
    {"true", create<nts::TrueComponent>},
    {"xor", create<nts::Xor>},
    {"2716", create<nts::Rom>},
    {"4001", create<nts::FourNor>},
    {"4008", create<nts::Adder>},
    {"4011", create<nts::FourNand>},
    {"4013", create<nts::FlipFlop>},
    {"4017", create<nts::Johnson>},
    {"4030", create<nts::FourXor>},
    {"4040", create<nts::Counter>},
    {"4069", create<nts::SixNot>},
    {"4071", create<nts::FourOr>},
    {"4081", create<nts::FourAnd>},
    {"4512", create<nts::Selector>},
    {"4514", create<nts::Decoder>},
    {"4801", create<nts::Ram>},
    {"4094", create<nts::ShiftRegister>},
};

std::unique_ptr<nts::IComponent> nts::ComponentFactory::createComponent(std::string type)
{
    if (nts::ComponentFactory::ctorList.find(type) == nts::ComponentFactory::ctorList.end())
        throw nts::ComponentFactory::BadComponentTypeException();
    return nts::ComponentFactory::ctorList[type]();
}
