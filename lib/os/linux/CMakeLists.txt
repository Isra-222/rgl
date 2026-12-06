add_rgl_library(rglOs
	internal/objects.cpp

	#sys
	sys/mman.cpp
	sys/time.cpp
	sys/futex.cpp
	sys/process.cpp
	sys/thread.cpp
	sys/stat.cpp
	sys/ioctl.cpp

	#root
	mutex.cpp
	pthread.cpp
	sched.cpp
	fcntl.cpp
	dirent.cpp
	unistd.cpp
)
