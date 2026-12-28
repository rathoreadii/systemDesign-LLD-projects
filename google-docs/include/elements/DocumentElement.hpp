#pragma once
#include <string>

// Abstract base class(interface) for all elements inside a Document
class DocumentElement
{
public:
    virtual ~DocumentElement() = default;
    virtual std::string render() const = 0;
};