#include "Semaphore.hpp"
#include "ThreadGuard.hpp"
#include "ChargingStation.hpp"

#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>
#include <memory>
#include <stdexcept>

namespace {

//  Mutex dedicat pentru a evita amestecarea liniilor afisate la consola
std::mutex coutMutex;

void safePrint(const std::string& message) {
    std::lock_guard<std::mutex> lock(coutMutex);
    std::cout << message << "\n";
}

//  Functia executata de fiecare fir de executie
void chargeCarWorker(int carId,
                     Semaphore& chargerSlots,
                     std::shared_ptr<StationController> controller) {
    //  Prindem exceptiile in acelasi thread; o exceptie neprinsa ar apela std::terminate()
    try {
        safePrint("[Masina #" + std::to_string(carId) + "] Asteapta un post liber...");

        //  RAII pe semafor: acquire() aici, release() automat la iesirea din try
        SemaphoreGuard slotGuard(chargerSlots);

        safePrint("[Masina #" + std::to_string(carId) + "] A ocupat un post. Incarcare in curs...");
        std::this_thread::sleep_for(std::chrono::milliseconds(80 + (carId % 3) * 30));

        //  Simulam o defectiune pe masina #4 pentru a demonstra eliberarea RAII la exceptie
        if (carId == 4) {
            throw std::runtime_error("eroare conector incarcare");
        }

        //  Cream o sesiune cu proprietate unica
        int energy = 20 + (carId * 5);
        auto session = std::make_unique<ChargingSession>(carId, energy);

        //  Mutam proprietatea sesiunii in controller
        controller->recordSession(std::move(session));

        safePrint("[Masina #" + std::to_string(carId) + "] Incarcare finalizata (" +
                  std::to_string(energy) + " kWh). Elibereaza postul.");
    } catch (const std::exception& ex) {
        safePrint("[Masina #" + std::to_string(carId) + "] EXCEPTIE: " + ex.what() +
                  " -> SemaphoreGuard a eliberat deja postul!");
    }
}

void demoThreadsAndSemaphores() {
    std::cout << "=========================================================\n";
    std::cout << "1. THREAD-URI, SEMAFOR RAII, LOCK_GUARD SI SMART POINTERS\n";
    std::cout << "=========================================================\n";

    //  Maxim 3 masini pot incarca simultan
    Semaphore chargingSlots(3);

    //  Controller partajat intre toate firele de executie prin shared_ptr
    auto controller = std::make_shared<StationController>("Timisoara SuperHub");
    std::cout << "use_count initial controller: " << controller.use_count() << "\n\n";

    {
        //  ThreadGuard garanteaza apelarea join() la iesirea din acest bloc
        std::vector<ThreadGuard> carThreads;
        carThreads.reserve(8);

        for (int carId = 1; carId <= 8; ++carId) {
            carThreads.emplace_back(
                std::thread(chargeCarWorker, carId, std::ref(chargingSlots), controller)
            );
        }
    }   //  Aici destructorii ThreadGuard asteapta finalizarea tuturor celor 8 thread-uri

    std::cout << "\n--- Rezumat dupa finalizarea tuturor thread-urilor ---\n";
    std::cout << "Sesiuni finalizate cu succes: " << controller->getCompletedCount()
              << " / 8 (masina #4 a esuat)\n";
    std::cout << "Energie totala livrata: " << controller->getTotalDeliveredKWh() << " kWh\n";
    std::cout << "use_count controller dupa join: " << controller.use_count() << "\n";
}

void demoScopedLockNoDeadlock() {
    std::cout << "\n=========================================================\n";
    std::cout << "2. SCOPED_LOCK: TRANSFER CONCURENT FARA DEADLOCK\n";
    std::cout << "=========================================================\n";

    BatteryBank bankA("Baterie_Nord", 1000);
    BatteryBank bankB("Baterie_Sud", 1000);

    {
        //  Doua thread-uri fac transferuri in directii opuse simultan
        ThreadGuard t1(std::thread([&]() {
            for (int i = 0; i < 500; ++i) {
                BatteryBank::transferEnergy(bankA, bankB, 1);
            }
        }));

        ThreadGuard t2(std::thread([&]() {
            for (int i = 0; i < 500; ++i) {
                BatteryBank::transferEnergy(bankB, bankA, 1);
            }
        }));
    }   //  join() automat

    int finalA = bankA.getEnergy();
    int finalB = bankB.getEnergy();
    std::cout << bankA.getName() << ": " << finalA << " kWh\n";
    std::cout << bankB.getName() << ": " << finalB << " kWh\n";
    std::cout << "Suma totala conservata (fara data race / deadlock): "
              << (finalA + finalB) << " kWh\n";
}

void demoSharedAndWeakPtrCycleBreak() {
    std::cout << "\n=========================================================\n";
    std::cout << "3. SHARED_PTR SI WEAK_PTR (RUPEREA CICLULUI DE REFERINTE)\n";
    std::cout << "=========================================================\n";

    std::shared_ptr<ChargerBay> persistentBay = std::make_shared<ChargerBay>(101);

    {
        auto hub = std::make_shared<StationController>("Hub_Centru");
        hub->attachPrimaryBay(persistentBay);
        persistentBay->setController(hub);  //  Foloseste weak_ptr intern

        std::cout << "use_count(hub) = " << hub.use_count()
                  << " (weak_ptr NU il incrementeaza)\n";
        std::cout << "use_count(persistentBay) = " << persistentBay.use_count() << "\n";

        persistentBay->reportStatus();
    }   //  hub este distrus corect aici

    std::cout << "\nDupa distrugerea lui hub, verificam starea prin weak_ptr:\n";
    persistentBay->reportStatus();
}

}   //  namespace

int main() {
    demoThreadsAndSemaphores();
    demoScopedLockNoDeadlock();
    demoSharedAndWeakPtrCycleBreak();

    std::cout << "\n=========================================================\n";
    std::cout << "FINAL MAIN - TOATE RESURSELE ELIBERATE AUTOMAT PRIN RAII\n";
    std::cout << "=========================================================\n";
    return 0;
}