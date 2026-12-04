#include "rgl/async/mutex.h"

using namespace rgl;

//Mutex 
mutex::~mutex() { pthread_mutex_destroy(&mutex_); }
void mutex::trylock() { pthread_mutex_trylock(&mutex_); }
void mutex::lock() { pthread_mutex_lock(&mutex_); }
void mutex::unlock() { pthread_mutex_unlock(&mutex_); }

//Condition variable
condition_variable::~condition_variable() { pthread_cond_destroy(&cond_); }

void condition_variable::notify_one() { pthread_cond_signal(&cond_); }
void condition_variable::notify_all() { pthread_cond_broadcast(&cond_); }