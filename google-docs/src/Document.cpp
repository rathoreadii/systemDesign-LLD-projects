#include "Document.hpp"

using namespace std;

void Document::addElement(unique_ptr<DocumentElement> element)
{
    if (element)
    {
        elements.push_back(move(element));
    }
}

unique_ptr<DocumentElement> Document::popLastElement()
{
    if (elements.empty())
    {
        return nullptr;
    }

    auto last = move(elements.back());
    elements.pop_back();
    return last;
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

bool Document::isEmpty() const
{
    return elements.empty();
}