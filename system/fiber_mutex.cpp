#include "fiber_mutex.h"

void FiberMutex::lock() {
    mutex_.lock();
}

bool FiberMutex::try_lock() {
    return mutex_.try_lock();
}

void FiberMutex::unlock() {
    mutex_.unlock();
}