#include "ChargingStation.hpp"
#include <iostream>
#include <utility>

//  --- ChargingSession ---
ChargingSession::ChargingSession(int id, int kwh)
    : carId(id), energyDeliveredKWh(kwh) {
    std::cout << "  [ChargingSession Ctor] Creata sesiune pentru masina #"
              << carId << " (" << energyDeliveredKWh << " kWh)\n";
}

ChargingSession::~ChargingSession() {
    std::cout << "  [ChargingSession Dtor] Eliberata sesiune pentru masina #"
              << carId << "\n";
}

//  --- BatteryBank ---
BatteryBank::BatteryBank(std::string bankName, int initialEnergy)
    : name(std::move(bankName)), energyKWh(initialEnergy) {}

int BatteryBank::getEnergy() const {
    std::lock_guard<std::mutex> lock(mtx);
    return energyKWh;
}

void BatteryBank::transferEnergy(BatteryBank& from, BatteryBank& to, int amount) {
    //  Evitam auto-transferul
    if (&from == &to) {
        return;
    }

    //  C++17 std::scoped_lock blocheaza ambele mutex-uri fara risc de deadlock
    //  chiar daca doua thread-uri apeleaza transfer(A, B) si transfer(B, A) simultan
    std::scoped_lock lock(from.mtx, to.mtx);
    if (from.energyKWh >= amount) {
        from.energyKWh -= amount;
        to.energyKWh += amount;
    }
}

//  --- StationController ---
StationController::StationController(std::string name)
    : hubName(std::move(name)), totalDeliveredKWh(0) {
    std::cout << "[StationController Ctor] Hub pornit: " << hubName << "\n";
}

StationController::~StationController() {
    std::cout << "[StationController Dtor] Hub oprit: " << hubName << "\n";
}

void StationController::recordSession(std::unique_ptr<ChargingSession> session) {
    //  Protejam datele interne ale obiectului partajat cu lock_guard
    std::lock_guard<std::mutex> lock(dataMtx);
    if (session != nullptr) {
        totalDeliveredKWh += session->getEnergyKWh();
        //  Transferam proprietatea unica in vector folosind std::move
        completedSessions.push_back(std::move(session));
    }
}

int StationController::getTotalDeliveredKWh() const {
    std::lock_guard<std::mutex> lock(dataMtx);
    return totalDeliveredKWh;
}

size_t StationController::getCompletedCount() const {
    std::lock_guard<std::mutex> lock(dataMtx);
    return completedSessions.size();
}

void StationController::attachPrimaryBay(std::shared_ptr<ChargerBay> bay) {
    primaryBay = std::move(bay);
}

//  --- ChargerBay ---
ChargerBay::ChargerBay(int id) : bayId(id) {
    std::cout << "[ChargerBay Ctor] Post de incarcare #" << bayId << " activat\n";
}

ChargerBay::~ChargerBay() {
    std::cout << "[ChargerBay Dtor] Post de incarcare #" << bayId << " dezactivat\n";
}

void ChargerBay::setController(const std::shared_ptr<StationController>& ctrl) {
    controllerRef = ctrl;   //  weak_ptr observa fara sa creasca use_count
}

void ChargerBay::reportStatus() const {
    //  lock() incearca sa obtina temporar un shared_ptr valid
    if (auto ctrl = controllerRef.lock()) {
        std::cout << "  [ChargerBay #" << bayId << "] Conectat la hub-ul '"
                  << ctrl->getHubName() << "' (use_count temporar = "
                  << ctrl.use_count() << ")\n";
    } else {
        std::cout << "  [ChargerBay #" << bayId
                  << "] Controller-ul nu mai exista (weak_ptr expired = "
                  << controllerRef.expired() << ")\n";
    }
}