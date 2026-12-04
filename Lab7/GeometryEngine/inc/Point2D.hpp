#ifndef POINT2D_HPP
#define POINT2D_HPP

#include <iostream>

namespace Geo {
namespace Math {

class Point2D {
private:
    double x;
    double y;

public:
    Point2D(double xVal = 0.0, double yVal = 0.0);

    //  Operatori de atribuire (copy si move)
    Point2D& operator=(const Point2D& rhs);
    Point2D& operator=(Point2D&& rhs) noexcept;

    //  Operator membru: permite p1 + p2
    Point2D operator+(const Point2D& rhs) const;

    //  Functii friend: necesare cand operandul din stanga nu este Point2D
    friend Point2D operator+(double offset, const Point2D& p);
    friend std::ostream& operator<<(std::ostream& os, const Point2D& p);

    double getX() const { return x; }
    double getY() const { return y; }
};

Point2D operator+(double offset, const Point2D& p);
std::ostream& operator<<(std::ostream& os, const Point2D& p);

}   //  namespace Math
}   //  namespace Geo

#endif