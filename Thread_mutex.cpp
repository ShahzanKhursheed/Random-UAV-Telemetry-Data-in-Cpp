#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>

std::mutex counterMutex;
int sharedCounter = 0;   // protected by mutex

std::atomic<int> atomicCounter(0);   // safe on its own, no mutex needed

void incrementWithMutex() {
    for (int i = 0; i < 10000; i++) {
        std::lock_guard<std::mutex> lock(counterMutex);   // RAII - auto-unlocks
        sharedCounter++;
    }
}

void incrementAtomic() {
    for (int i = 0; i < 10000; i++) {
        atomicCounter++;   // safe without any manual locking
    }
}

int main() {
    // Two threads both incrementing the SAME mutex-protected counter safely
    std::thread t1(incrementWithMutex);
    std::thread t2(incrementWithMutex);
    t1.join();
    t2.join();
    std::cout << "Final sharedCounter (mutex-protected): " << sharedCounter << std::endl;
    // Expected: 20000 - correct because the mutex prevented a race condition

    // Two threads incrementing an atomic counter
    std::thread t3(incrementAtomic);
    std::thread t4(incrementAtomic);
    t3.join();
    t4.join();
    std::cout << "Final atomicCounter: " << atomicCounter << std::endl;
    // Expected: 20000 - correct because atomic guarantees safety automatically

    return 0;
}