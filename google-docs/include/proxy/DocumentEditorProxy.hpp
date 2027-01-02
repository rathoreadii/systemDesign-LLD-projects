#pragma once
#include "IDocumentEditor.hpp"
#include "UserRole.hpp"
#include <memory>
#include <string>

class DocumentEditorProxy : public IDocumentEditor
{
private:
    IDocumentEditor &realEditor;
    std::string userName;
    UserRole role;

    bool canEdit() const;
    bool isOwner() const;
    void logDenied(const std::string &action) const;

public:
    DocumentEditorProxy(IDocumentEditor &editor, std::string userName, UserRole role);

    void addText(const std::string &text) override;
    void addStyledText(const std::string &text, bool bold = false, bool italic = false, bool underline = false) override;
    void addImage(const std::string &imagePath) override;
    void addNewLine() override;
    void addTab() override;

    void removeLastElement() override;
    bool undo() override;
    bool redo() override;

    std::string renderDocument() const override;
    std::string exportDocument() const override;
    bool saveDocument() override;

    void setStorageStrategy(std::unique_ptr<Persistance> newStorage) override;
    void setExportStrategy(std::unique_ptr<ExportStrategy> newExporter) override;
};
