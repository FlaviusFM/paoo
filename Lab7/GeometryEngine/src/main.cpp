#include "Point2D.hpp"
#include "Rectangle.hpp"
#include "Triangle.hpp"
#include "SceneRenderer.hpp"
#include <iostream>
#include <vector>
#include <utility>

//  Modul 2 de utilizare a unui namespace: aducem selectiv doar clasele dorite
using Geo::Shapes::Rectangle;
using Geo::Shapes::Triangle;
using Geo::Shapes::Shape2D;
using Geo::Shapes::IRenderable;

//  Modul 3 de utilizare a unui namespace: aducem intregul namespace Scene
using namespace Geo::Scene;

int main() {
    std::cout << "=========================================================\n";
    std::cout << "1. NAMESPACES SI SUPRAINCARCAREA OPERATORILOR (Point2D)\n";
    std::cout << "=========================================================\n";
    //  Modul 1 de utilizare a unui namespace: calificare completa cu ::
    Geo::Math::Point2D p1(2.0, 3.0);
    Geo::Math::Point2D p2(4.0, 5.0);

    //  Operator membru + si operator friend <<
    Geo::Math::Point2D pSum = p1 + p2;
    std::cout << "p1 + p2 = " << pSum << "\n";

    //  Operator liber friend: operandul din stanga este double, nu Point2D
    Geo::Math::Point2D pShifted = 10.0 + p1;
    std::cout << "10.0 + p1 = " << pShifted << "\n";

    std::cout << "\n=========================================================\n";
    std::cout << "2. COPY ASSIGNMENT SI MOVE ASSIGNMENT PE SUBCLASE\n";
    std::cout << "=========================================================\n";
    Rectangle r1("Rect_A", p1, 10.0, 5.0);
    Rectangle r2("Rect_B", p2, 3.0, 4.0);
    Rectangle r3("Rect_C", Geo::Math::Point2D(1.0, 1.0), 2.0, 2.0);

    //  Copy assignment inlantuit (a = b = c)
    r3 = r2 = r1;
    r3.draw();

    //  Auto-atribuire (self-assignment) - ramane valida
    r1 = r1;
    r1.draw();

    //  Operator+ pe dreptunghiuri + Move assignment din obiect temporar / std::move
    Rectangle rCombined("Temp", Geo::Math::Point2D(0.0, 0.0), 1.0, 1.0);
    rCombined = r1 + r2;    //  Apel move assignment din rvalue temporar
    rCombined.draw();

    Triangle t1("Tri_Alpha", Geo::Math::Point2D(0.0, 0.0), 10.0, 6.0);
    Triangle t2("Tri_Beta", Geo::Math::Point2D(5.0, 5.0), 4.0, 3.0);

    //  Move assignment explicit cu std::move
    t2 = std::move(t1);
    std::cout << "Dupa std::move(t1) in t2:\n";
    t2.draw();
    t1.draw();  //  Sursa t1 a ramas golita (label = null)

    std::cout << "\n=========================================================\n";
    std::cout << "3. POLIMORFISM: INTERFATA, CLASA ABSTRACTA, VIRTUAL\n";
    std::cout << "=========================================================\n";
    //  IRenderable iface; // EROARE: interfata are functii pur virtuale
    //  Shape2D base("X", p1); // EROARE: clasa abstracta nu poate fi instantiata

    //  Alocare dinamica si stocare prin pointeri la interfata IRenderable*
    std::vector<IRenderable*> sceneItems;
    sceneItems.push_back(new Rectangle("Fereastra", Geo::Math::Point2D(1.0, 2.0), 8.0, 4.0));
    sceneItems.push_back(new Triangle("Acoperis", Geo::Math::Point2D(1.0, 6.0), 8.0, 3.0));

    //  Apel functii din namespace Geo::Scene (late binding prin pointeri)
    renderAll(sceneItems);
    std::cout << "Arie totala scena: " << computeTotalArea(sceneItems) << "\n";

    //  Late binding prin referinta la clasa de baza Shape2D&
    std::cout << "\nComparatie functie virtuala obisnuita describe():\n";
    Rectangle rectSample("Card", Geo::Math::Point2D(0.0, 0.0), 6.0, 2.0);
    Triangle triSample("Sageata", Geo::Math::Point2D(2.0, 2.0), 4.0, 5.0);
    inspectShape(rectSample);   //  Apeleaza Rectangle::describe() (suprascrisa)
    inspectShape(triSample);    //  Apeleaza Shape2D::describe() (mostenita)

    std::cout << "\nEliberare obiecte alocate dinamic prin pointer la interfata:\n";
    for (IRenderable* item : sceneItems) {
        //  Destructorul virtual din IRenderable asigura apelarea destructorului derivat
        delete item;
    }
    sceneItems.clear();

    std::cout << "\n=========================================================\n";
    std::cout << "FINAL MAIN - DISTRUGERE AUTOMATA OBIECTE DE PE STIVA\n";
    std::cout << "=========================================================\n";
    return 0;
}