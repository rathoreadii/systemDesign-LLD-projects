#include "decorators/BoldDecorator.hpp"
#include <utility>

using namespace std;

BoldDecorator::BoldDecorator(unique_ptr<DocumentElement> element)
    : ElementDecorator(move(element)) {}

string BoldDecorator::render() const
{
    return "**" + wrappedElement->render() + "**";
}