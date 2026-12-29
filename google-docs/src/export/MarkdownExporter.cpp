#include "export/MarkdownExporter.hpp"
#include "Document.hpp"

using namespace std;

string MarkdownExporter::exportDocument(const Document &doc) const
{
    return "# Exported Markdown Document\n\n" + doc.render() +
           "\n---\n*Elements: " + to_string(doc.getElementCount()) + "*\n";
}