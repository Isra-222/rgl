#include "rgl/async/thread.h"
#include "rgl/os/pthread.h"
#include "rgl/os/sys/time.h"

using namespace rgl;

void thread::start_thread(thread_state_base* state){
	if(sys::pthread_create(&handle_, nullptr, thread_routine, state) != 0){
		delete state;
		abort();
	}
}

void thread::join() {
    pthread_join(handle_, nullptr);
    joined_ = true;
    handle_ = nullptr;
}
void thread::detach() {
    pthread_detach(handle_);
    handle_ = nullptr;
}

//this_thread
RGL_SHARED void sleep(long long ns){
	int64_t sec = ns / 1000000000LL;
	long nsec = ns % 1000000000LL;

	sys::timespec ts = { sec, nsec};
	sys::nanosleep(&ts, nullptr);
}

RGL_SHARED void this_thread::yield() { sys::sched_yield(); }
RGL_SHARED uint64_t this_thread::get_id() { return static_cast<uint64_t>(sys::pthread_self().handle->tid); }