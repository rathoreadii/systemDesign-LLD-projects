#include "export/HtmlExporter.hpp"
#include "Document.hpp"

using namespace std;

string HtmlExporter::exportDocument(const Document &doc) const
{
    string body = doc.render();
    string html;

    for (char ch : body)
    {
        if (ch == '\n')
            html += "<br>\n ";
        else if (ch == '\t')
            html += "&emsp;";
        else
            html += ch;
    }

    return "<!DOCTYPE html>\n<html>\n<head>\n<title>Exported HTML Document</title>\n</head>\n<body>\n   <div class=\"doc-container\">\n " + html + "\n  </div>\n</body>\n</html>\n";
}