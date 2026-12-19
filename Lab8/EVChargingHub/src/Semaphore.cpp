#include "Semaphore.hpp"

Semaphore::Semaphore(int initialCount) : count(initialCount) {}

void Semaphore::acquire() {
    //  cv.wait() are nevoie de unique_lock deoarece deblocheaza mutex-ul cat timp asteapta
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this]() { return count > 0; });
    --count;
}

void Semaphore::release() {
    {
        std::lock_guard<std::mutex> lock(mtx);
        ++count;
    }
    cv.notify_one();    //  Trezeste un fir de executie care asteapta
}

SemaphoreGuard::SemaphoreGuard(Semaphore& s) : sem(s) {
    sem.acquire();
}

SemaphoreGuard::~SemaphoreGuard() {
    sem.release();
}