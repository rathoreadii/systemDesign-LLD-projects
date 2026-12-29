#pragma once
#include "elements/DocumentElement.hpp"
#include <memory>
#include <utility>

// Base Decorator: IS-A DocumentElement and HAS-A DocumentElement
class ElementDecorator : public DocumentElement
{
protected:
    std::unique_ptr<DocumentElement> wrappedElement;

public:
    explicit ElementDecorator(std::unique_ptr<DocumentElement> element)
        : wrappedElement(std::move(element)) {}

    virtual ~ElementDecorator() = default;
};