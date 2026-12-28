#pragma once
#include "Document.hpp"
#include "storage/Persistance.hpp"
#include <memory>
#include <string>

class DocumentEditor
{
private:
    std::unique_ptr<Document> document;
    std::unique_ptr<Persistance> storage;
    mutable std::string renderedCache;
    mutable bool isDirty;

public:
    DocumentEditor(std::unique_ptr<Document> doc, std::unique_ptr<Persistance> storageStrategy);

    void addText(const std::string &text);
    void addImage(const std::string &imagePath);
    void addNewLine();
    void addTab();

    std::string renderDocument() const;
    bool saveDocument();
    void setStorageStrategy(std::unique_ptr<Persistance> newStorage);
};