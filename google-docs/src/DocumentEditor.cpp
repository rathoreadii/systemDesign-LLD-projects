#include "DocumentEditor.hpp"
#include "elements/TextElement.hpp"
#include "elements/ImageElement.hpp"
#include "elements/NewLineElement.hpp"
#include "elements/TabElement.hpp"
#include <utility>

using namespace std;

DocumentEditor::DocumentEditor(unique_ptr<Document> doc, unique_ptr<Persistance> storageStrategy)
    : document(move(doc)), storage(move(storageStrategy)), isDirty(true) {}

void DocumentEditor::addText(const string &text)
{
    document->addElement(make_unique<TextElement>(text));
    isDirty = true;
}

void DocumentEditor::addImage(const string &imagePath)
{
    document->addElement(make_unique<ImageElement>(imagePath));
    isDirty = true;
}

void DocumentEditor::addNewLine()
{
    document->addElement(make_unique<NewLineElement>());
    isDirty = true;
}

void DocumentEditor::addTab()
{
    document->addElement(make_unique<TabElement>());
    isDirty = true;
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