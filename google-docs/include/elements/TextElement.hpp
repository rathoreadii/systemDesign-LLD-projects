#pragma once
#include <string>
#include "DocumentElement.hpp"

class TextElement : public DocumentElement
{
private:
    std::string text;

public:
    explicit TextElement(std::string text);
    std::string render() const override;
};