#include "Shape2D.hpp"
#include <cstring>
#include <iostream>
#include <utility>

namespace Geo {
namespace Shapes {

Shape2D::Shape2D(const char* shapeLabel, const Geo::Math::Point2D& pos)
    : origin(pos.getX(), pos.getY()), label(nullptr) {
    if (shapeLabel != nullptr) {
        label = new char[std::strlen(shapeLabel) + 1];
        std::strcpy(label, shapeLabel);
    }
}

Shape2D::Shape2D(const Shape2D& rhs)
    : origin(rhs.origin.getX(), rhs.origin.getY()), label(nullptr) {
    if (rhs.label != nullptr) {
        label = new char[std::strlen(rhs.label) + 1];
        std::strcpy(label, rhs.label);
    }
}

Shape2D::Shape2D(Shape2D&& rhs) noexcept
    : origin(rhs.origin.getX(), rhs.origin.getY()), label(rhs.label) {
    rhs.label = nullptr;
}

Shape2D::~Shape2D() {
    std::cout << "[Shape2D Dtor] Eliberare memorie pentru eticheta: "
              << (label ? label : "(null)") << "\n";
    delete[] label;
    label = nullptr;
}

//  Copy assignment: sigur la auto-atribuire si exceptii (copiere intai, delete apoi)
Shape2D& Shape2D::operator=(const Shape2D& rhs) {
    std::cout << "[Shape2D Copy Assignment] " << getLabel()
              << " = " << rhs.getLabel() << "\n";

    char* oldLabel = label;
    if (rhs.label != nullptr) {
        label = new char[std::strlen(rhs.label) + 1];
        std::strcpy(label, rhs.label);
    } else {
        label = nullptr;
    }
    delete[] oldLabel;

    origin = rhs.origin;
    return *this;
}

//  Move assignment: elibereaza resursa veche, preia pointerul nou si goleste sursa
Shape2D& Shape2D::operator=(Shape2D&& rhs) noexcept {
    std::cout << "[Shape2D Move Assignment] Mutare resursa din "
              << rhs.getLabel() << "\n";

    if (this != &rhs) {
        delete[] label;
        label = rhs.label;
        rhs.label = nullptr;
        origin = std::move(rhs.origin);
    }
    return *this;
}

void Shape2D::describe() const {
    std::cout << "[Shape2D::describe] Forma '" << getLabel()
              << "' la originea " << origin << "\n";
}

}   //  namespace Shapes
}   //  namespace Geo