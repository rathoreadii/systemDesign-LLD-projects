#pragma once
#include <string>

class Document;

// Strategy Interface for exporting a Document into different formats
class ExportStrategy
{
public:
    virtual ~ExportStrategy() = default;
    virtual std::string exportDocument(const Document &doc) const = 0;
};