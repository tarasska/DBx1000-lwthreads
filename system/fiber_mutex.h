#pragma once

#include "global.h"

class FiberMutex {
public:
    void lock() {
        mutex_.lock();
    }
    
    void unlock() {
        mutex_.unlock();
    }
private:
    boost::fibers::mutex mutex_;    
};
