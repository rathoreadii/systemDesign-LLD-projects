#pragma once
#include "elements/DocumentElement.hpp"
#include <memory>
#include <vector>
#include <string>

class Document
{
private:
    std::vector<std::unique_ptr<DocumentElement>> elements;

public:
    void addElement(std::unique_ptr<DocumentElement> element);
    std::string render() const;
    size_t getElementCount() const;
};