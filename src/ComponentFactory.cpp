#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include <memory>

std::unique_ptr<nts::IComponent> nts::ComponentFactory::CreateComponent(std::string type)
{
    if (this->ctorList[type])
        return this->ctorList[type]();
    throw nts::ComponentFactory::BadComponentTypeException();
}
