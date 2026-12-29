#pragma once
#include "ElementDecorator.hpp"
#include <string>

class UnderlineDecorator : public ElementDecorator
{
public:
    explicit UnderlineDecorator(std::unique_ptr<DocumentElement> element);
    std::string render() const override;
};