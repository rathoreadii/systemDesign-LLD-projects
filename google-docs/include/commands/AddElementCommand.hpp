#pragma once
#include "Command.hpp"
#include "../Document.hpp"
#include "elements/DocumentElement.hpp"
#include <memory>

class AddElementCommand : public Command
{
private:
    Document &document;
    std::unique_ptr<DocumentElement> element;

public:
    AddElementCommand(Document &doc, std::unique_ptr<DocumentElement> elem);
    void execute() override;
    void undo() override;
};