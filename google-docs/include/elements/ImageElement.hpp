#pragma once
#include <string>
#include "DocumentElement.hpp"

class ImageElement : public DocumentElement
{
private:
    std::string imagePath;

public:
    explicit ImageElement(std::string imagePath);
    std::string render() const override;
};