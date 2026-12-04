set(nostd_comp "")

if(RGL_DEBUG)
	list(APPEND nostd_comp
		-g
	)
else()
	list(APPEND nostd_comp
		-O3
	)
endif()


add_library(rglNostd STATIC
	virtual.cpp
	start.cpp
	tls.cpp
	guard.cpp
	helper.cpp
)

target_compile_options(rglNostd PRIVATE
	-fdiagnostics-color=always 
    -fno-rtti
    -fno-exceptions 
    -fno-stack-protector 
    -fno-unwind-tables 
    -fno-asynchronous-unwind-tables
    -Wno-nullability-completeness

    -nostdinc
    -nostdinc++
    -ffreestanding

    ${nostd_comp}
)
target_link_options(rglNostd PRIVATE ${rgl_link_flags})

target_include_directories(rglNostd PRIVATE
	"$<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/includes>"
)