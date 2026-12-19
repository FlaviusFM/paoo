#ifndef SEMAPHORE_HPP
#define SEMAPHORE_HPP

#include <mutex>
#include <condition_variable>

//  Semafor implementat cu mutex si condition_variable
class Semaphore {
private:
    std::mutex mtx;
    std::condition_variable cv;
    int count;

public:
    explicit Semaphore(int initialCount);

    void acquire();
    void release();
};

//  Clasa RAII pentru semafor
class SemaphoreGuard {
private:
    Semaphore& sem;

public:
    explicit SemaphoreGuard(Semaphore& s);
    ~SemaphoreGuard();

    //  Copierea este interzisa
    SemaphoreGuard(const SemaphoreGuard&) = delete;
    SemaphoreGuard& operator=(const SemaphoreGuard&) = delete;
};

#endif