#ifndef CHARGING_STATION_HPP
#define CHARGING_STATION_HPP

#include <string>
#include <vector>
#include <memory>
#include <mutex>

//  1. Sesiune de incarcare - detinuta exclusiv prin std::unique_ptr
class ChargingSession {
private:
    int carId;
    int energyDeliveredKWh;

public:
    ChargingSession(int id, int kwh);
    ~ChargingSession();

    int getCarId() const { return carId; }
    int getEnergyKWh() const { return energyDeliveredKWh; }
};

//  2. Baterie tampon - folosita pentru demonstratia std::scoped_lock
class BatteryBank {
private:
    std::string name;
    int energyKWh;
    mutable std::mutex mtx;

public:
    BatteryBank(std::string bankName, int initialEnergy);

    int getEnergy() const;
    std::string getName() const { return name; }

    //  Blocheaza ambele mutex-uri simultan fara risc de deadlock
    static void transferEnergy(BatteryBank& from, BatteryBank& to, int amount);
};

class ChargerBay;

//  3. Controller partajat intre thread-uri prin std::shared_ptr
class StationController {
private:
    std::string hubName;
    int totalDeliveredKWh;
    mutable std::mutex dataMtx; //  Contorul shared_ptr e thread-safe, dar datele interne NU

    std::vector<std::unique_ptr<ChargingSession>> completedSessions;
    std::shared_ptr<ChargerBay> primaryBay; //  Detine bay-ul

public:
    explicit StationController(std::string name);
    ~StationController();

    void recordSession(std::unique_ptr<ChargingSession> session);
    int getTotalDeliveredKWh() const;
    size_t getCompletedCount() const;
    std::string getHubName() const { return hubName; }

    void attachPrimaryBay(std::shared_ptr<ChargerBay> bay);
};

//  4. Statie fizica - foloseste std::weak_ptr spre controller pentru a rupe ciclul de referinte
class ChargerBay {
private:
    int bayId;
    //  Daca ar fi shared_ptr<StationController>, ar aparea un ciclu si obiectele nu s-ar sterge
    std::weak_ptr<StationController> controllerRef;

public:
    explicit ChargerBay(int id);
    ~ChargerBay();

    void setController(const std::shared_ptr<StationController>& ctrl);
    void reportStatus() const;
};

#endif