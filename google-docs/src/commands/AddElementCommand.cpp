#include "commands/AddElementCommand.hpp"
#include <utility>

using namespace std;

AddElementCommand::AddElementCommand(Document &doc, unique_ptr<DocumentElement> elem)
    : document(doc), element(move(elem)) {}

void AddElementCommand::execute()
{
    if (element)
    {
        document.addElement(move(element));
    }
}

void AddElementCommand::undo()
{
    element = document.popLastElement();
}