#pragma once

#include <boost/fiber/all.hpp>

class FiberMutex {
public:
    void lock();
    
    void unlock();
private:
    boost::fibers::mutex mutex_;    
};
