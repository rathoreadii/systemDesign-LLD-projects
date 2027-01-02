#include "proxy/DocumentEditorProxy.hpp"
#include <iostream>
#include <utility>

using namespace std;

DocumentEditorProxy::DocumentEditorProxy(IDocumentEditor &editor, string userName, UserRole role)
    : realEditor(editor), userName(move(userName)), role(role) {}

bool DocumentEditorProxy::canEdit() const
{
    return role == UserRole::EDITOR || role == UserRole::OWNER;
}

bool DocumentEditorProxy::isOwner() const
{
    return role == UserRole::OWNER;
}

void DocumentEditorProxy::logDenied(const string &action) const
{
    cerr << "[Access Denied] User '" << userName << "' does not have permission to: " << action << "\n";
}

void DocumentEditorProxy::addText(const string &text)
{
    if (!canEdit())
        return logDenied("addText");
    realEditor.addText(text);
}

void DocumentEditorProxy::addStyledText(const string &text, bool bold, bool italic, bool underline)
{
    if (!canEdit())
        return logDenied("addStyledText");
    realEditor.addStyledText(text, bold, italic, underline);
}

void DocumentEditorProxy::addImage(const string &imagePath)
{
    if (!canEdit())
        return logDenied("addImage");
    realEditor.addImage(imagePath);
}

void DocumentEditorProxy::addNewLine()
{
    if (!canEdit())
        return logDenied("addNewLine");
    realEditor.addNewLine();
}

void DocumentEditorProxy::addTab()
{
    if (!canEdit())
        return logDenied("addTab");
    realEditor.addTab();
}

void DocumentEditorProxy::removeLastElement()
{
    if (!canEdit())
        return logDenied("removeLastElement");
    realEditor.removeLastElement();
}

bool DocumentEditorProxy::undo()
{
    if (!canEdit())
    {
        logDenied("undo");
        return false;
    }
    return realEditor.undo();
}

bool DocumentEditorProxy::redo()
{
    if (!canEdit())
    {
        logDenied("redo");
        return false;
    }
    return realEditor.redo();
}

string DocumentEditorProxy::renderDocument() const
{
    return realEditor.renderDocument();
}

string DocumentEditorProxy::exportDocument() const
{
    return realEditor.exportDocument();
}

bool DocumentEditorProxy::saveDocument()
{
    if (!canEdit())
    {
        logDenied("saveDocument");
        return false;
    }
    return realEditor.saveDocument();
}

void DocumentEditorProxy::setStorageStrategy(unique_ptr<Persistance> newStorage)
{
    if (!isOwner())
        return logDenied("setStorageStrategy");
    realEditor.setStorageStrategy(move(newStorage));
}

void DocumentEditorProxy::setExportStrategy(unique_ptr<ExportStrategy> newExporter)
{
    if (!isOwner())
        return logDenied("setExportStrategy");
    realEditor.setExportStrategy(move(newExporter));
}