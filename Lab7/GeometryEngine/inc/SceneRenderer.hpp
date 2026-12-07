#ifndef SCENE_RENDERER_HPP
#define SCENE_RENDERER_HPP

#include "IRenderable.hpp"
#include "Shape2D.hpp"
#include <vector>

namespace Geo {
namespace Scene {

//  Randare polimorfica printr-un vector de pointeri la interfata
void renderAll(const std::vector<Geo::Shapes::IRenderable*>& items);

//  Calcul arie totala folosind interfata comuna
double computeTotalArea(const std::vector<Geo::Shapes::IRenderable*>& items);

//  Late binding prin referinta la clasa de baza
void inspectShape(const Geo::Shapes::Shape2D& shape);

}   //  namespace Scene
}   //  namespace Geo

#endif