#include "rgl/time/anemo.h"

using namespace rgl;

anemo::system_clock::time_point anemo::system_clock::now() {
    sys::timespec ts;
    clock_gettime(sys::CLOCK_REALTIME, &ts);
    int64_t total_ns = (ts.tv_sec * 1000000000LL) + ts.tv_nsec;
    return time_point(duration(total_ns));
}

anemo::steady_clock::time_point anemo::steady_clock::now(){
    sys::timespec ts;
    clock_gettime(sys::CLOCK_MONOTONIC, &ts);
    
    int64_t total_ns = (ts.tv_sec * 1000000000LL) + ts.tv_nsec;
    
    return time_point(duration(total_ns));
}