#ifndef SHAPE2D_HPP
#define SHAPE2D_HPP

#include "IRenderable.hpp"
#include "Point2D.hpp"

namespace Geo {
namespace Shapes {

//  Clasa abstracta: mosteneste IRenderable si nu implementeaza draw() si area()
class Shape2D : public IRenderable {
protected:
    //  Membri protected: accesibili direct in clasele derivate
    Geo::Math::Point2D origin;
    char* label;    //  Resursa alocata pe heap pentru a ilustra copy/move assignment

public:
    Shape2D(const char* shapeLabel, const Geo::Math::Point2D& pos);
    Shape2D(const Shape2D& rhs);
    Shape2D(Shape2D&& rhs) noexcept;
    virtual ~Shape2D();

    //  Operatori de atribuire obligatorii: copy assignment si move assignment
    Shape2D& operator=(const Shape2D& rhs);
    Shape2D& operator=(Shape2D&& rhs) noexcept;

    //  Functie virtuala cu implementare implicita (poate fi suprascrisa sau mostenita)
    virtual void describe() const;

    const char* getLabel() const { return label ? label : "(moved/empty)"; }
    const Geo::Math::Point2D& getOrigin() const { return origin; }
};

}   //  namespace Shapes
}   //  namespace Geo

#endif