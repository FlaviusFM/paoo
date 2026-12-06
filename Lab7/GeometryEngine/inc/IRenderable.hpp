#ifndef IRENDERABLE_HPP
#define IRENDERABLE_HPP

namespace Geo {
namespace Shapes {

//  Interfata pura: doar functii pur virtuale si destructor virtual
class IRenderable {
public:
    virtual void draw() const = 0;
    virtual double area() const = 0;

    //  Destructor virtual: permite delete sigur printr-un pointer IRenderable*
    virtual ~IRenderable() = default;
};

}   //  namespace Shapes
}   //  namespace Geo

#endif