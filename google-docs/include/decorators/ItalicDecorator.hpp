#pragma once
#include "ElementDecorator.hpp"
#include <string>

class ItalicDecorator : public ElementDecorator
{
public:
    explicit ItalicDecorator(std::unique_ptr<DocumentElement> element);
    std::string render() const override;
};