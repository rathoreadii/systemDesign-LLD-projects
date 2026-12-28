#include "elements/ImageElement.hpp"
#include <utility>

using namespace std;

ImageElement::ImageElement(string imagePath) : imagePath(move(imagePath)) {}

string ImageElement::render() const
{
    return "[Image: " + imagePath + "]";
}