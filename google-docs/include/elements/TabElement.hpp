#pragma once
#include "DocumentElement.hpp"

class TabElement : public DocumentElement
{
public:
    std::string render() const override;
};