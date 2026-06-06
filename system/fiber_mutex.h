#pragma once

#include <boost/fiber/all.hpp>

class FiberMutex {
public:
    void lock();

    bool try_lock();
    
    void unlock();
private:
    boost::fibers::mutex mutex_;    
};
