#include "fiber_mutex.h"

void FiberMutex::lock() {
    mutex_.lock();
}

void FiberMutex::unlock() {
    mutex_.unlock();
}