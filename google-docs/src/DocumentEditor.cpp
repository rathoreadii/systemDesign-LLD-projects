#include "DocumentEditor.hpp"
#include "commands/AddElementCommand.hpp"
#include "commands/RemoveLastElementCommand.hpp"
#include "decorators/BoldDecorator.hpp"
#include "decorators/ItalicDecorator.hpp"
#include "decorators/UnderlineDecorator.hpp"
#include "elements/TextElement.hpp"
#include "elements/ImageElement.hpp"
#include "elements/NewLineElement.hpp"
#include "elements/TabElement.hpp"
#include "export/PlainTextExporter.hpp"
#include <utility>

using namespace std;

DocumentEditor::DocumentEditor(
    unique_ptr<Document> doc,
    unique_ptr<Persistance> storageStrategy,
    unique_ptr<ExportStrategy> exportStrategy)
    : document(move(doc)),
      storage(move(storageStrategy)),
      exporter(exportStrategy ? move(exportStrategy) : make_unique<PlainTextExporter>()),
      isDirty(true) {}

void DocumentEditor::executeCommand(unique_ptr<Command> cmd)
{
    cmd->execute();
    undoStack.push(move(cmd));
    while (!redoStack.empty())
    {
        redoStack.pop();
    }
    isDirty = true;
}

void DocumentEditor::addText(const string &text)
{
    executeCommand(make_unique<AddElementCommand>(*document, make_unique<TextElement>(text)));
}

void DocumentEditor::addStyledText(const string &text, bool bold, bool italic, bool underline)
{
    unique_ptr<DocumentElement> element = make_unique<TextElement>(text);

    if (bold)
    {
        element = make_unique<BoldDecorator>(move(element));
    }
    if (italic)
    {
        element = make_unique<ItalicDecorator>(move(element));
    }
    if (underline)
    {
        element = make_unique<UnderlineDecorator>(move(element));
    }
    executeCommand(make_unique<AddElementCommand>(*document, move(element)));
}

void DocumentEditor::addImage(const string &imagePath)
{
    executeCommand(make_unique<AddElementCommand>(*document, make_unique<ImageElement>(imagePath)));
}

void DocumentEditor::addNewLine()
{
    executeCommand(make_unique<AddElementCommand>(*document, make_unique<NewLineElement>()));
}

void DocumentEditor::addTab()
{
    executeCommand(make_unique<AddElementCommand>(*document, make_unique<TabElement>()));
}

void DocumentEditor::removeLastElement()
{
    if (!document->isEmpty())
    {
        executeCommand(make_unique<RemoveLastElementCommand>(*document));
    }
}

bool DocumentEditor::undo()
{
    if (undoStack.empty())
    {
        return false;
    }
    auto cmd = move(undoStack.top());
    undoStack.pop();
    cmd->undo();
    redoStack.push(move(cmd));
    isDirty = true;
    return true;
}

bool DocumentEditor::redo()
{
    if (redoStack.empty())
    {
        return false;
    }
    auto cmd = move(redoStack.top());
    redoStack.pop();
    cmd->execute();
    undoStack.push(move(cmd));
    isDirty = true;
    return true;
}

string DocumentEditor::renderDocument() const
{
    if (isDirty)
    {
        renderedCache = document->render();
        isDirty = false;
    }
    return renderedCache;
}

string DocumentEditor::exportDocument() const
{
    return exporter->exportDocument(*document);
}

bool DocumentEditor::saveDocument()
{
    if (storage)
    {
        return storage->save(renderDocument());
    }
    return false;
}

void DocumentEditor::setStorageStrategy(unique_ptr<Persistance> newStorage)
{
    storage = move(newStorage);
}

void DocumentEditor::setExportStrategy(unique_ptr<ExportStrategy> newExporter)
{
    if (newExporter)
    {
        exporter = move(newExporter);
    }
}