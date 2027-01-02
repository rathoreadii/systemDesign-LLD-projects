#include "Document.hpp"
#include "DocumentEditor.hpp"
#include "export/HtmlExporter.hpp"
#include "export/MarkdownExporter.hpp"
#include "proxy/DocumentEditorProxy.hpp"
// #include "storage/DBStorage.hpp"
#include "storage/FileStorage.hpp"
#include <iostream>
#include <memory>

using namespace std;

int main()
{
    // Core shared DocumentEditor instance
    DocumentEditor coreEditor(
        make_unique<Document>(),
        make_unique<FileStorage>("exported_doc.html"),
        make_unique<MarkdownExporter>());

    // Create role-based proxies around the same document
    DocumentEditorProxy ownerSession(coreEditor, "Aditya (Owner)", UserRole::OWNER);
    DocumentEditorProxy editorSession(coreEditor, "Collaborator (Editor)", UserRole::EDITOR);
    DocumentEditorProxy viewerSession(coreEditor, "Guest (Viewer)", UserRole::VIEWER);

    // 1. Owner composes document
    ownerSession.addStyledText("Google Docs LLD Architecture", true, false, true);
    ownerSession.addNewLine();
    ownerSession.addTab();
    ownerSession.addText("Built with SOLID, Decorator, Command, Strategy, and Proxy patterns.");
    ownerSession.addNewLine();

    // 2. Editor adds content
    editorSession.addImage("class_diagram.png");
    editorSession.addNewLine();

    // 3. Viewer attempts unauthorized edit (blocked by Proxy)
    viewerSession.addText("Unauthorized text injection");
    viewerSession.undo();

    // 4. Viewer reads & exports in Markdown
    cout << "=== Markdown Export (Viewer Session) ===\n";
    cout << viewerSession.exportDocument();
    cout << "========================================\n\n";

    // 5. Editor tries to change export format (blocked), Owner succeeds
    editorSession.setExportStrategy(make_unique<HtmlExporter>());
    ownerSession.setExportStrategy(make_unique<HtmlExporter>());

    cout << "=== HTML Export (Owner Session) ===\n";
    cout << ownerSession.exportDocument();
    cout << "====================================\n\n";

    // 6. Save HTML output to disk
    ownerSession.saveDocument();

    return 0;
}