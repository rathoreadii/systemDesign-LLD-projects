#pragma once
#include "ExportStrategy.hpp"
#include <string>

class PlainTextExporter : public ExportStrategy
{
public:
    std::string exportDocument(const Document &doc) const override;
};