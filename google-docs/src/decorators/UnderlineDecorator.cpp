#include "decorators/UnderlineDecorator.hpp"
#include <utility>

using namespace std;

UnderlineDecorator::UnderlineDecorator(unique_ptr<DocumentElement> element)
    : ElementDecorator(move(element)) {}

string UnderlineDecorator::render() const
{
    return "<u>" + wrappedElement->render() + "</u>";
}