#include "Document.hpp"

using namespace std;

void Document::addElement(unique_ptr<DocumentElement> element)
{
    if (element)
    {
        elements.push_back(move(element));
    }
}

string Document::render() const
{
    string result;
    for (const auto &element : elements)
    {
        result += element->render();
    }
    return result;
}

size_t Document::getElementCount() const
{
    return elements.size();
}