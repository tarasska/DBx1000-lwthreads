#include "fiber_mutex.h"

void FiberMutex::lock() {
    // mutex_.lock();

    bool expected = false;
    while (locked_.load(std::memory_order_relaxed) || !locked_.compare_exchange_strong(expected, true)) {
        boost::this_fiber::yield();
        expected = false;
    }
    //printf("Locked.\n");
}

bool FiberMutex::try_lock() {
    // return mutex_.try_lock();
    bool expected = false;
    return locked_.compare_exchange_strong(expected, true);
}

void FiberMutex::unlock() {
    // mutex_.unlock();
    locked_.store(false);
    //printf("Unlocked.\n");
}