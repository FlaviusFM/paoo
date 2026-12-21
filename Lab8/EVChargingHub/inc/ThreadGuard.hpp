#ifndef THREAD_GUARD_HPP
#define THREAD_GUARD_HPP

#include <thread>
#include <utility>

//  Wrapper RAII pentru std::thread
class ThreadGuard {
private:
    std::thread worker;

public:
    explicit ThreadGuard(std::thread t) : worker(std::move(t)) {}

    ~ThreadGuard() {
        if (worker.joinable()) {
            worker.join();
        }
    }

    //  Interzicem copierea, dar permitem mutarea
    ThreadGuard(const ThreadGuard&) = delete;
    ThreadGuard& operator=(const ThreadGuard&) = delete;

    ThreadGuard(ThreadGuard&& other) noexcept = default;
    ThreadGuard& operator=(ThreadGuard&& other) noexcept = default;
};

#endif