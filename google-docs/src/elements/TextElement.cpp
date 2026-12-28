#include "elements/TextElement.hpp"
#include <utility>

using namespace std;

TextElement::TextElement(string text) : text(move(text)) {}

string TextElement::render() const
{
    return text;
}