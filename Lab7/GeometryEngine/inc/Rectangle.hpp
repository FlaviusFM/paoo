#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "Shape2D.hpp"

namespace Geo {
namespace Shapes {

//  Subclasa 1: implementeaza functiile pur virtuale si suprascrie describe()
class Rectangle : public Shape2D {
private:
    double width;
    double height;

public:
    Rectangle(const char* shapeLabel, const Geo::Math::Point2D& pos,
              double w, double h);
    Rectangle(const Rectangle& rhs);
    Rectangle(Rectangle&& rhs) noexcept;
    ~Rectangle() override;

    //  Copy si Move assignment (apeleaza explicit operator= din clasa de baza)
    Rectangle& operator=(const Rectangle& rhs);
    Rectangle& operator=(Rectangle&& rhs) noexcept;

    //  Operator+ pentru combinarea dimensiunilor a doua dreptunghiuri
    Rectangle operator+(const Rectangle& rhs) const;

    void draw() const override;
    double area() const override;
    void describe() const override;
};

}   //  namespace Shapes
}   //  namespace Geo

#endif