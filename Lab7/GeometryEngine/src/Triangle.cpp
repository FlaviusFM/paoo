#include "Triangle.hpp"
#include <iostream>
#include <utility>

namespace Geo {
namespace Shapes {

Triangle::Triangle(const char* shapeLabel, const Geo::Math::Point2D& pos,
                   double b, double h)
    : Shape2D(shapeLabel, pos), base(b), height(h) {}

Triangle::Triangle(const Triangle& rhs)
    : Shape2D(rhs), base(rhs.base), height(rhs.height) {}

Triangle::Triangle(Triangle&& rhs) noexcept
    : Shape2D(std::move(rhs)), base(rhs.base), height(rhs.height) {
    rhs.base = 0.0;
    rhs.height = 0.0;
}

Triangle::~Triangle() {
    std::cout << "[Triangle Dtor] Distrugere triunghi: " << getLabel() << "\n";
}

Triangle& Triangle::operator=(const Triangle& rhs) {
    Shape2D::operator=(rhs);    //  Copiaza partea de baza
    base = rhs.base;
    height = rhs.height;
    return *this;
}

Triangle& Triangle::operator=(Triangle&& rhs) noexcept {
    if (this != &rhs) {
        Shape2D::operator=(std::move(rhs)); //  Muta partea de baza
        base = rhs.base;
        height = rhs.height;
        rhs.base = 0.0;
        rhs.height = 0.0;
    }
    return *this;
}

void Triangle::draw() const {
    std::cout << "  [Triangle]  '" << getLabel() << "' la " << origin
              << " | baza: " << base << ", inaltime: " << height
              << " | arie = " << area() << "\n";
}

double Triangle::area() const {
    return 0.5 * base * height;
}

}   //  namespace Shapes
}   //  namespace Geo