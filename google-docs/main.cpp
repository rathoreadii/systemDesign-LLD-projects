#include "Document.hpp"
#include "DocumentEditor.hpp"
#include "storage/DBStorage.hpp"
#include "storage/FileStorage.hpp"
#include <iostream>
#include <memory>

using namespace std;

int main()
{
    // Create a new document
    auto document = make_unique<Document>();

    // Create a file storage strategy
    auto fileStorage = make_unique<FileStorage>("saved_document.txt");

    // Create a document editor with the document and storage strategy
    DocumentEditor editor(move(document), move(fileStorage));

    // Add elements to the document
    editor.addText("Hello, World!");
    editor.addNewLine();
    editor.addImage("image.png");
    editor.addTab();
    editor.addText("This is a tabbed text.");

    // Render the document
    string renderedDocument = editor.renderDocument();
    cout << "Rendered Document:\n"
         << renderedDocument << endl;

    // Save the document using the current storage strategy (FileStorage)
    if (editor.saveDocument())
    {
        cout << "Document saved successfully using FileStorage." << endl;
    }
    else
    {
        cout << "Failed to save document using FileStorage." << endl;
    }

    // Change storage strategy to DBStorage
    auto dbStorage = make_unique<DBStorage>("my_database_connection_string");
    editor.setStorageStrategy(move(dbStorage));

    // Save the document using the new storage strategy (DBStorage)
    if (editor.saveDocument())
    {
        cout << "Document saved successfully using DBStorage." << endl;
    }
    else
    {
        cout << "Failed to save document using DBStorage." << endl;
    }

    return 0;
}