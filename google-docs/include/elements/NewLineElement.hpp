#pragma once
#include "DocumentElement.hpp"

class NewLineElement : public DocumentElement
{
public:
    std::string render() const override;
};