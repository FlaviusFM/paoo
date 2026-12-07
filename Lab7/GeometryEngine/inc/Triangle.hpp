#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "Shape2D.hpp"

namespace Geo {
namespace Shapes {

//  Subclasa 2: implementeaza functiile pur virtuale si mosteneste describe() din Shape2D
class Triangle : public Shape2D {
private:
    double base;
    double height;

public:
    Triangle(const char* shapeLabel, const Geo::Math::Point2D& pos,
             double b, double h);
    Triangle(const Triangle& rhs);
    Triangle(Triangle&& rhs) noexcept;
    ~Triangle() override;

    //  Copy si Move assignment
    Triangle& operator=(const Triangle& rhs);
    Triangle& operator=(Triangle&& rhs) noexcept;

    void draw() const override;
    double area() const override;
};

}   //  namespace Shapes
}   //  namespace Geo

#endif