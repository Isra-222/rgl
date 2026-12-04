#include "rgl/math/random.h"

RGL_SHARED rgl::randomEngine& rgl::getGlobalEngine() {
    thread_local randomEngine global_rng(random_device());
    return global_rng;
}