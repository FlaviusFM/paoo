#include "SceneRenderer.hpp"
#include <iostream>

namespace Geo {
namespace Scene {

void renderAll(const std::vector<Geo::Shapes::IRenderable*>& items) {
    std::cout << "--- Randare scena (" << items.size() << " obiecte) ---\n";
    for (const auto* item : items) {
        if (item != nullptr) {
            item->draw();
        }
    }
}

double computeTotalArea(const std::vector<Geo::Shapes::IRenderable*>& items) {
    double total = 0.0;
    for (const auto* item : items) {
        if (item != nullptr) {
            total += item->area();
        }
    }
    return total;
}

void inspectShape(const Geo::Shapes::Shape2D& shape) {
    shape.describe();
}

}   //  namespace Scene
}   //  namespace Geo