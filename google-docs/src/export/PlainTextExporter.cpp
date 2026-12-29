#include "export/PlainTextExporter.hpp"
#include "Document.hpp"

using namespace std;

string PlainTextExporter::exportDocument(const Document &doc) const
{
    return doc.render();
}