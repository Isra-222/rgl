cmake_minimum_required(VERSION 4.4.3)
project(rgl CXX ASM) # Regular Library

set(CMAKE_CXX_STANDARD 20)

# Esential flags
set(rgl_comp_flags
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
)

set(rgl_link_flags
    -nostdlib
    -nodefaultlibs
    -T ${CMAKE_CURRENT_SOURCE_DIR}/lib/os/linux/linker.ld
)

set(rcfg "${CMAKE_CURRENT_SOURCE_DIR}/includes/config/rgl.h")
set(riocfg "${CMAKE_CURRENT_SOURCE_DIR}/includes/config/ioctl.h")

if (NOT EXISTS "${rcfg}")
    message(STATUS "RGL: regular configure file is not generated. -- making it")
    file(WRITE "${rcfg}" [=[
#pragma once

/*
#ifndef RGL_NOT_OVERRIDE_GLOBAL_NEW
    #define RGL_NOT_OVERRIDE_GLOBAL_NEW
#endif
*/

#ifndef RGL_DEFAULT_STACK_SIZE
    #define RGL_DEFAULT_STACK_SIZE 1048576 // 1MB
#endif

#ifndef RGL_MAX_THREAD_DESTRUCTORS
    #define RGL_MAX_THREAD_DESTRUCTORS 64
#endif

#ifndef RGL_MAX_DESTRUCTORS
    #define RGL_MAX_DESTRUCTORS 256
#endif

#ifndef RGL_START_POINT
    #define RGL_START_POINT main
#endif

//#define RGL_START_POINT_NEED_ARGS

#ifndef RGL_SHARED
    #if defined(RGL_SHARED_BUILD)
        #if defined(_WIN32) || defined(WIN32)
            #define RGL_SHARED __declspec(dllexport)
        #elif defined(__linux__)
            #define RGL_SHARED __attribute__((visibility("default")))
        #else
            #define RGL_SHARED
        #endif
    #else
        #define RGL_SHARED
    #endif
#endif
    ]=])
endif()

if(NOT EXISTS "${riocfg}")
    message(STATUS "RGL: regular ioctl configure file is not generated -- making it")
    file(WRITE "${riocfg}" [=[
// ioctl.h - Configuration file
// 
// Use this file to define custom ioctl requests.
// - IOCTL_REQUEST(name) -> Expands to: static ioctl_request name;
// Remember to define these static members in your corresponding .cpp file (e.g., rgl/lib/os/sys/ioctl.cpp).


// Terminal defaults ->
    IOCTL_REQUEST(tcgets2)
    IOCTL_REQUEST(tcsets2)
    IOCTL_REQUEST(tcsetsw2)
    IOCTL_REQUEST(tcsetsf2)
    IOCTL_REQUEST(tiocgptn) 
    IOCTL_REQUEST(tiocsptlck) 
    IOCTL_REQUEST(tiocgdev) 
    IOCTL_REQUEST(tiocsig) 

    IOCTL_REQUEST(tiocgpkt)
    IOCTL_REQUEST(tiocgptlck)
    IOCTL_REQUEST(tiocgexcl)
    IOCTL_REQUEST(tiocgptpeer)

    //static ioctl_request tiocgiso7816;
    //static ioctl_request tiocsiso7816;
//-------------------------
    ]=])
endif()


if(RGL_STATIC_FLAGS)
    set(rgl_compile_rsp "${CMAKE_CURRENT_SOURCE_DIR}/includes/config/rgl_compile.rsp")
    set(rgl_link_rsp    "${CMAKE_CURRENT_SOURCE_DIR}/includes/config/rgl_link.rsp")

    if(NOT EXISTS "${rgl_compile_rsp}")
        message(STATUS "RGL: regular compiler flags is not generated ... making it")

        string(JOIN "\n" rgl_compile_rsp_content ${rgl_comp_flags})
        file(WRITE "${rgl_compile_rsp}" "${rgl_compile_rsp_content}\n")
    endif()

    if(NOT EXISTS "${rgl_link_rsp}")
        message(STATUS "RGL: regular linker flags is not generated ... making it")

        string(JOIN "\n" rgl_link_rsp_content ${rgl_link_flags})
        file(WRITE "${rgl_link_rsp}" "${rgl_link_rsp_content}\n")
    endif()
endif()

message(STATUS "RGL: all configuration files in rule")


# Configuration flags libraries
list(APPEND rgl_comp_flags
    -Wall
    -Wextra
)

if(RGL_SHARED_BUILD)
    message(FATAL_ERROR "RGL: RGL_SHARED_BUILD is not accepted yet. Use static build instead.")
endif()

set(rgl_lib_type STATIC)
set(rgl_comp_def "")
message(STATUS "RGL: Static rgl compilation on")

if(RGL_DEBUG)
    message(STATUS "RGL: Regular library in mode debug")
    list(APPEND rgl_comp_flags
        -g
    )
else()
    message(STATUS "RGL: Regular library in mode relase")
    list(APPEND rgl_comp_flags
        -Werror
        -O3
    )
endif()

function(add_rgl_library target_name)
    add_library(${target_name} STATIC ${ARGN})

    target_compile_options(${target_name} PRIVATE 
        ${rgl_comp_flags}         
        -fvisibility=hidden
        -fPIC
    )
    target_compile_definitions(${target_name} PRIVATE ${rgl_comp_def})
    target_link_options(${target_name} PRIVATE  -nostdlib -nodefaultlibs)
    target_include_directories(${target_name} PRIVATE
        "$<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/includes>"
    )
endfunction()

add_subdirectory(lib/nostd)
add_subdirectory(lib/Asm)
add_subdirectory(lib)

set(rgl_obj
    $<TARGET_OBJECTS:rglCore> 
    $<TARGET_OBJECTS:rglIo> 
    $<TARGET_OBJECTS:rglAsync>
    $<TARGET_OBJECTS:rglString>
    $<TARGET_OBJECTS:rglMath>
    $<TARGET_OBJECTS:rglOs>
    $<TARGET_OBJECTS:rglMem>
    $<TARGET_OBJECTS:rglTime>

    $<TARGET_OBJECTS:rglNostd>
    $<TARGET_OBJECTS:rglAsm>
)


add_library(rgl ${rgl_lib_type} ${rgl_obj})

target_compile_options(rgl PRIVATE ${rgl_comp_flags})
target_link_options(rgl PRIVATE ${rgl_link_flags})

target_include_directories(rgl PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/includes>
    $<INSTALL_INTERFACE:include>
)

if(RGL_BUILD_TESTS)
    message(STATUS "RGL: Tests/Benchmarks enabled (RGL_BUILD_TESTS=ON)")
    add_executable(rgl_benckmark benchmark/main.cpp)

    target_link_libraries(rgl_benckmark PRIVATE rgl)

    target_compile_options(rgl_benckmark PRIVATE ${rgl_comp_flags})
    target_link_options(rgl_benckmark PRIVATE ${rgl_link_flags})

endif()