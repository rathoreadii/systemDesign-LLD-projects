#pragma once
#include "Command.hpp"
#include "../Document.hpp"
#include "../elements/DocumentElement.hpp"
#include <memory>

class RemoveLastElementCommand : public Command
{
private:
    Document &document;
    std::unique_ptr<DocumentElement> removedElement;

public:
    explicit RemoveLastElementCommand(Document &doc);
    void execute() override;
    void undo() override;
};