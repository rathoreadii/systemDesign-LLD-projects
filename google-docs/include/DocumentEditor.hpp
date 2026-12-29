#pragma once
#include "Document.hpp"
#include "commands/Command.hpp"
#include "storage/Persistance.hpp"
#include <memory>
#include <string>
#include <stack>

class DocumentEditor
{
private:
    std::unique_ptr<Document> document;
    std::unique_ptr<Persistance> storage;
    std::stack<std::unique_ptr<Command>> undoStack;
    std::stack<std::unique_ptr<Command>> redoStack;

    mutable std::string renderedCache;
    mutable bool isDirty;

    void executeCommand(std::unique_ptr<Command> cmd);

public:
    DocumentEditor(std::unique_ptr<Document> doc, std::unique_ptr<Persistance> storageStrategy);

    // Content addition
    void addText(const std::string &text);
    void addStyledText(const std::string &text, bool bold = false, bool italic = false, bool underline = false);
    void addImage(const std::string &imagePath);
    void addNewLine();
    void addTab();

    // Undo/Redo operations
    void removeLastElement();
    bool undo();
    bool redo();

    // Rendering and saving
    std::string renderDocument() const;
    bool saveDocument();
    void setStorageStrategy(std::unique_ptr<Persistance> newStorage);
};