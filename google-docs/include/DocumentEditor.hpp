#pragma once
#include "Document.hpp"
#include "IDocumentEditor.hpp"
#include "commands/Command.hpp"
#include "export/ExportStrategy.hpp"
#include "storage/Persistance.hpp"
#include <memory>
#include <string>
#include <stack>

class DocumentEditor : public IDocumentEditor
{
private:
    std::unique_ptr<Document> document;
    std::unique_ptr<Persistance> storage;
    std::unique_ptr<ExportStrategy> exporter;
    std::stack<std::unique_ptr<Command>> undoStack;
    std::stack<std::unique_ptr<Command>> redoStack;

    mutable std::string renderedCache;
    mutable bool isDirty;

    void executeCommand(std::unique_ptr<Command> cmd);

public:
    DocumentEditor(
        std::unique_ptr<Document> doc,
        std::unique_ptr<Persistance> storageStrategy,
        std::unique_ptr<ExportStrategy> exportStrategy = nullptr);

    // Content addition
    void addText(const std::string &text) override;
    void addStyledText(const std::string &text, bool bold = false, bool italic = false, bool underline = false) override;
    void addImage(const std::string &imagePath) override;
    void addNewLine() override;
    void addTab() override;

    // Undo/Redo operations
    void removeLastElement() override;
    bool undo() override;
    bool redo() override;

    // Rendering and saving
    std::string renderDocument() const override;
    std::string exportDocument() const override;
    bool saveDocument() override;

    void setStorageStrategy(std::unique_ptr<Persistance> newStorage) override;
    void setExportStrategy(std::unique_ptr<ExportStrategy> newExporter) override;
};