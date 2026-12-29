#include "Document.hpp"
#include "DocumentEditor.hpp"
#include "storage/DBStorage.hpp"
#include "storage/FileStorage.hpp"
#include <iostream>
#include <memory>

using namespace std;

int main()
{
    auto doc = make_unique<Document>();
    auto fileStorage = make_unique<FileStorage>("saved_document.txt");
    DocumentEditor editor(move(doc), move(fileStorage));

    // 1. Compose with Decorator Pattern (Bold, Italic, Underline)
    editor.addStyledText("System Design - Low Level Design", true, false, true);
    editor.addNewLine();
    editor.addTab();
    editor.addText("Implementing ");
    editor.addStyledText("Decorator & Command Patterns", true, true, false);
    editor.addText(" in C++.");
    editor.addNewLine();
    editor.addImage("architecture_v2.png");
    editor.addNewLine();

    cout << "=== Initial Document ===\n";
    cout << editor.renderDocument();
    cout << "========================\n\n";

    // 2. Test Undo (removes NewLine, then Image)
    editor.undo();
    editor.undo();
    cout << "=== After 2x Undo ===\n";
    cout << editor.renderDocument();
    cout << "\n=====================\n\n";

    // 3. Test Redo (restores Image)
    editor.redo();
    cout << "=== After 1x Redo ===\n";
    cout << editor.renderDocument();
    cout << "\n=====================\n\n";

    // 4. Save final state
    editor.saveDocument();

    return 0;
}