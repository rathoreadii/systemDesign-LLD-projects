#pragma once
#include "export/ExportStrategy.hpp"
#include "storage/Persistance.hpp"
#include <string>
#include <memory>

// Subject Interface shared by DocumentEditor (RealSubject) and DocumentEditorProxy
class IDocumentEditor
{
public:
    virtual ~IDocumentEditor() = default;

    virtual void addText(const std::string &text) = 0;
    virtual void addStyledText(const std::string &text, bool bold = false, bool italic = false, bool underline = false) = 0;
    virtual void addImage(const std::string &imagePath) = 0;
    virtual void addNewLine() = 0;
    virtual void addTab() = 0;

    virtual void removeLastElement() = 0;
    virtual bool undo() = 0;
    virtual bool redo() = 0;

    virtual std::string renderDocument() const = 0;
    virtual std::string exportDocument() const = 0;
    virtual bool saveDocument() = 0;

    virtual void setStorageStrategy(std::unique_ptr<Persistance> newStorage) = 0;
    virtual void setExportStrategy(std::unique_ptr<ExportStrategy> newExporter) = 0;
};