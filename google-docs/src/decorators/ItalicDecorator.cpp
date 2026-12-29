#include "decorators/ItalicDecorator.hpp"
#include <utility>

using namespace std;

ItalicDecorator::ItalicDecorator(unique_ptr<DocumentElement> element)
    : ElementDecorator(move(element)) {}

string ItalicDecorator::render() const
{
    return "_" + wrappedElement->render() + "_";
}