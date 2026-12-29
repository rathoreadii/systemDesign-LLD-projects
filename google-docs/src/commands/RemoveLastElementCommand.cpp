#include "commands/RemoveLastElementCommand.hpp"
#include <utility>

using namespace std;

RemoveLastElementCommand::RemoveLastElementCommand(Document &doc)
    : document(doc), removedElement(nullptr) {}

void RemoveLastElementCommand::execute()
{
    removedElement = document.popLastElement();
}

void RemoveLastElementCommand::undo()
{
    if (removedElement)
    {
        document.addElement(move(removedElement));
    }
}