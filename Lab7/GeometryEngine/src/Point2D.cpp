#include "Point2D.hpp"

namespace Geo {
namespace Math {

Point2D::Point2D(double xVal, double yVal) : x(xVal), y(yVal) {}

Point2D& Point2D::operator=(const Point2D& rhs) {
    if (this != &rhs) {
        x = rhs.x;
        y = rhs.y;
    }
    return *this;
}

Point2D& Point2D::operator=(Point2D&& rhs) noexcept {
    if (this != &rhs) {
        x = rhs.x;
        y = rhs.y;
        rhs.x = 0.0;
        rhs.y = 0.0;
    }
    return *this;
}

Point2D Point2D::operator+(const Point2D& rhs) const {
    return Point2D(x + rhs.x, y + rhs.y);
}

//  Operator liber friend: permite expresia 10.0 + p1
Point2D operator+(double offset, const Point2D& p) {
    return Point2D(offset + p.x, offset + p.y);
}

std::ostream& operator<<(std::ostream& os, const Point2D& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}

}   //  namespace Math
}   //  namespace Geo