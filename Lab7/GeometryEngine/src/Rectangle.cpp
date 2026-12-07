#include "Rectangle.hpp"
#include <iostream>
#include <utility>

namespace Geo {
namespace Shapes {

Rectangle::Rectangle(const char* shapeLabel, const Geo::Math::Point2D& pos,
                     double w, double h)
    : Shape2D(shapeLabel, pos), width(w), height(h) {}

Rectangle::Rectangle(const Rectangle& rhs)
    : Shape2D(rhs), width(rhs.width), height(rhs.height) {}

Rectangle::Rectangle(Rectangle&& rhs) noexcept
    : Shape2D(std::move(rhs)), width(rhs.width), height(rhs.height) {
    rhs.width = 0.0;
    rhs.height = 0.0;
}

Rectangle::~Rectangle() {
    std::cout << "[Rectangle Dtor] Distrugere dreptunghi: " << getLabel() << "\n";
}

Rectangle& Rectangle::operator=(const Rectangle& rhs) {
    Shape2D::operator=(rhs);    //  Copiaza partea de baza (label + origin)
    width = rhs.width;
    height = rhs.height;
    return *this;
}

Rectangle& Rectangle::operator=(Rectangle&& rhs) noexcept {
    if (this != &rhs) {
        Shape2D::operator=(std::move(rhs)); //  Muta partea de baza
        width = rhs.width;
        height = rhs.height;
        rhs.width = 0.0;
        rhs.height = 0.0;
    }
    return *this;
}

Rectangle Rectangle::operator+(const Rectangle& rhs) const {
    return Rectangle("CombinedRect", origin + rhs.origin,
                     width + rhs.width, height + rhs.height);
}

void Rectangle::draw() const {
    std::cout << "  [Rectangle] '" << getLabel() << "' la " << origin
              << " | dimensiuni: " << width << " x " << height
              << " | arie = " << area() << "\n";
}

double Rectangle::area() const {
    return width * height;
}

void Rectangle::describe() const {
    std::cout << "[Rectangle::describe] Dreptunghi suprascris '" << getLabel()
              << "' (" << width << "x" << height << ") la " << origin << "\n";
}

}   //  namespace Shapes
}   //  namespace Geo