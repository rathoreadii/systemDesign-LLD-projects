#pragma once
#include "ElementDecorator.hpp"
#include <string>

class BoldDecorator : public ElementDecorator
{
public:
    explicit BoldDecorator(std::unique_ptr<DocumentElement> element);
    std::string render() const override;
};