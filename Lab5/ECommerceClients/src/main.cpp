#include "VIPCustomer.hpp"
#include <vector>
#include <utility>

int main() {
    std::cout << "=========================================================\n";
    std::cout << "ITEM 10: OPERATORII DE ATRIBUIRE RETURNEAZA REFERINTA *this\n";
    std::cout << "=========================================================\n";
    Customer c1("Ana", 100, 2, 250.0);
    Customer c2("Bogdan", 50, 1, 80.0);
    Customer c3("Carla", 300, 4, 920.0);

    c1 = c2 = c3;
    (c1 += 50) += 150;

    c1.printInfo("c1 dupa (c1 = c2 = c3) si += inlantuit");
    c2.printInfo("c2 dupa (c1 = c2 = c3)");

    std::cout << "\n=========================================================\n";
    std::cout << "ITEM 11: GESTIONAREA AUTO-ATRIBUIRII (SELF-ASSIGNMENT)\n";
    std::cout << "=========================================================\n";
    std::vector<Customer> clients;
    clients.reserve(2);
    clients.emplace_back("Elena", 400, 3, 540.0);
    clients.emplace_back("Radu", 120, 1, 99.0);

    size_t i = 0;
    size_t j = 0;
    clients[i] = clients[j];

    clients[0].printInfo("clients[0] dupa clients[0] = clients[0] (ramane valid)");

    std::cout << "\n=========================================================\n";
    std::cout << "ITEM 12: COPIEREA TUTUROR PARTILOR UNUI OBIECT (IERARHIE)\n";
    std::cout << "=========================================================\n";
    VIPCustomer vipOriginal("Mihai", 1200, 5, 2100.0, 3, 15.0);
    vipOriginal.printInfo("vipOriginal");

    //  Testare Copy Constructor derivat
    VIPCustomer vipCopy(vipOriginal);
    vipCopy.printInfo("vipCopy (creat prin Copy Ctor)");

    // Testare Copy Assignment derivat
    VIPCustomer vipTarget("Temp", 10, 0, 0.0, 1, 2.0);
    vipTarget = vipOriginal;
    vipTarget.printInfo("vipTarget (dupa vipTarget = vipOriginal)");

    std::cout << "\n=========================================================\n";
    std::cout << "C++11 BONUS: MOVE ASSIGNMENT (ELIBERARE VECHI + PRELUARE)\n";
    std::cout << "=========================================================\n";
    Customer donor("Donator", 900, 6, 1500.0);
    Customer receiver("Receptor", 20, 1, 45.0);

    receiver = std::move(donor);
    receiver.printInfo("receiver (a preluat cosul, vechiul cos a fost sters)");
    donor.printInfo("donor (a ramas golit, cart = nullptr)");

    std::cout << "\n=========================================================\n";
    std::cout << "FINAL MAIN - DISTRUGERE AUTOMATA\n";
    std::cout << "=========================================================\n";
    return 0;
}