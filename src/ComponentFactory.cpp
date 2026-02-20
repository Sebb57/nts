/*
** EPITECH PROJECT, 2026
** NanoTekSpice
** File description:
** ComponentFactory.cpp
*/

#include "ComponentFactory.hpp"

std::unordered_map<std::string, std::function<std::unique_ptr<nts::IComponent>()>> nts::ComponentFactory::ctorList = {
    {"input", create<nts::Input>},
    {"output", create<nts::Output>},
    {"true", create<nts::TrueComponent>},
    {"false", create<nts::FalseComponent>},
    {"clock", create<nts::Clock>},
    {"not", create<nts::Not>},
    {"and", create<nts::And>},
    {"or", create<nts::Or>},
    {"nor", create<nts::Nor>},
    {"xor", create<nts::Xor>},
    {"logger", create<nts::Logger>},
    {"2716", create<nts::Rom>},
    {"4001", create<nts::FourNor>},
    {"4008", create<nts::Adder>},
    {"4011", create<nts::FourNand>},
    {"4013", create<nts::FlipFlop>},
    {"4017", create<nts::Johnson>},
    {"4030", create<nts::FourXor>},
    {"4069", create<nts::SixNot>},
    {"4071", create<nts::FourOr>},
    {"4081", create<nts::FourAnd>},
    {"4512", create<nts::Selector>},
    {"4514", create<nts::Decoder>},
    {"4801", create<nts::Ram>},
    {"4040", create<nts::Counter>},
};

std::unique_ptr<nts::IComponent> nts::ComponentFactory::createComponent(std::string type)
{
    if (nts::ComponentFactory::ctorList.find(type) == nts::ComponentFactory::ctorList.end())
        throw nts::ComponentFactory::BadComponentTypeException();
    return nts::ComponentFactory::ctorList[type]();
}
